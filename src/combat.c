#include "pokemon.h"

int damage_compute(const Creature *attacker, const Creature *defender, const Move *m,
                   int *is_critical)
{
    *is_critical = 0;
    if (m->category == CAT_STATUT)
        return 0;

    int att, def;
    if (m->category == CAT_PHYSIQUE) {
        att = attacker->attack;
        def = defender->defense;
    } else {
        att = attacker->sp_attack;
        def = defender->sp_defense;
    }

    double dmg = (2.0 * attacker->level / 5 + 2) * m->power * att / def / 50 + 2;
    dmg = dmg * type_multiplier(m->type, defender->species->type);
    if (m->type == attacker->species->type)
        dmg = dmg * 1.5;
    if (rand() % 16 == 0) {
        dmg = dmg * 1.5;
        *is_critical = 1;
    }
    dmg = dmg * (85 + rand() % 16) / 100;

    int result = (int)dmg;
    if (result < 1)
        result = 1;
    return result;
}

int move_hits(const Move *m)
{
    return rand() % 100 < m->accuracy;
}

int move_use(Creature *attacker, Creature *defender, int move_index)
{
    MoveSlot *slot = &attacker->moves[move_index];

    if (attacker->status == STATUT_SOMMEIL) {
        printf("%s dort.\n", attacker->nickname);
        attacker->status = STATUT_AUCUN;
        return 0;
    }
    if (attacker->status == STATUT_PARALYSIE && rand() % 4 == 0) {
        printf("%s est paralyse.\n", attacker->nickname);
        return 0;
    }
    if (slot->pp <= 0) {
        printf("Plus de PP !\n");
        return 0;
    }

    slot->pp--;
    printf("%s utilise %s !\n", attacker->nickname, slot->move->name);
    if (!move_hits(slot->move)) {
        printf("Rate !\n");
        return 0;
    }

    int critical;
    int dmg = damage_compute(attacker, defender, slot->move, &critical);
    defender->hp = defender->hp - dmg;
    if (defender->hp < 0)
        defender->hp = 0;
    if (dmg > 0)
        printf("%s perd %d PV (%d/%d).\n", defender->nickname, dmg, defender->hp,
               defender->hp_max);

    if (slot->move->inflicts != STATUT_AUCUN && defender->status == STATUT_AUCUN &&
        rand() % 100 < slot->move->inflicts_chance) {
        defender->status = slot->move->inflicts;
        printf("%s a un probleme de statut.\n", defender->nickname);
    }
    return dmg;
}

void status_tick(Creature *c)
{
    if (c->status == STATUT_BRULE || c->status == STATUT_POISON) {
        int loss = c->hp_max / 10;
        if (loss < 1)
            loss = 1;
        c->hp = c->hp - loss;
        if (c->hp < 0)
            c->hp = 0;
        printf("%s perd %d PV a cause de son statut.\n", c->nickname, loss);
    }
}

int turn_order_first(const Creature *a, const Creature *b, int move_a, int move_b)
{
    int prio_a = a->moves[move_a].move->priority;
    int prio_b = b->moves[move_b].move->priority;
    if (prio_a != prio_b)
        return prio_a > prio_b;
    if (a->speed != b->speed)
        return a->speed > b->speed;
    return rand() % 2;
}

void battle_start_wild(Battle *b, Player *p, Creature wild)
{
    b->player = p;
    b->player_active = player_first_available(p);
    b->wild = wild;
    b->enemy_active = &b->wild;
    b->trainer = NULL;
    b->turn = 0;
    b->result = COMBAT_EN_COURS;
    p->pokedex_seen[wild.species->id] = 1;
}

void battle_start_trainer(Battle *b, Player *p, Trainer *t)
{
    b->player = p;
    b->player_active = player_first_available(p);
    b->trainer = t;
    b->enemy_active = &t->team[0];
    b->turn = 0;
    b->result = COMBAT_EN_COURS;
}

Action ai_choose_action(const Battle *b)
{
    Action a;
    a.kind = ACTION_ATTAQUE;
    a.index = 0;
    a.target_index = 0;

    const Creature *enemy = b->enemy_active;
    const Creature *target = b->player_active;
    double best = -1;

    for (int i = 0; i < enemy->nb_moves; i++) {
        const Move *m = enemy->moves[i].move;
        if (enemy->moves[i].pp <= 0)
            continue;
        double score = m->power * type_multiplier(m->type, target->species->type);
        if (score > best) {
            best = score;
            a.index = i;
        }
    }
    return a;
}

int battle_try_flee(const Battle *b)
{
    if (b->trainer != NULL)
        return 0;
    return b->player_active->speed >= b->enemy_active->speed || rand() % 2 == 0;
}

void battle_turn(Battle *b, Action player_action)
{
    Player *p = b->player;
    Creature *me = b->player_active;
    Creature *foe = b->enemy_active;
    Action enemy_action = ai_choose_action(b);

    if (player_action.kind == ACTION_FUITE) {
        if (battle_try_flee(b)) {
            printf("Vous fuyez.\n");
            b->result = COMBAT_FUITE;
            return;
        }
        printf("Impossible de fuir !\n");
        move_use(foe, me, enemy_action.index);
    } else if (player_action.kind == ACTION_CAPTURE) {
        Stack *s = &p->bag[player_action.index];
        if (b->trainer != NULL || s->quantity <= 0) {
            printf("Impossible.\n");
            return;
        }
        s->quantity--;
        if (capture_attempt(foe, s->item)) {
            printf("%s est capture !\n", foe->nickname);
            player_add_creature(p, *foe);
            b->result = COMBAT_CAPTURE;
            return;
        }
        printf("Rate, la creature s'echappe de la ball.\n");
        move_use(foe, me, enemy_action.index);
    } else if (player_action.kind == ACTION_OBJET) {
        if (!item_use_on_creature(&p->bag[player_action.index],
                                  &p->team[player_action.target_index])) {
            printf("Cela ne sert a rien.\n");
            return;
        }
        move_use(foe, me, enemy_action.index);
    } else if (player_action.kind == ACTION_CHANGER) {
        if (creature_is_fainted(&p->team[player_action.index]) ||
            &p->team[player_action.index] == me) {
            printf("Changement impossible.\n");
            return;
        }
        b->player_active = &p->team[player_action.index];
        me = b->player_active;
        move_use(foe, me, enemy_action.index);
    } else {
        if (turn_order_first(me, foe, player_action.index, enemy_action.index)) {
            move_use(me, foe, player_action.index);
            if (!creature_is_fainted(foe))
                move_use(foe, me, enemy_action.index);
        } else {
            move_use(foe, me, enemy_action.index);
            if (!creature_is_fainted(me))
                move_use(me, foe, player_action.index);
        }
    }

    status_tick(me);
    status_tick(foe);
    b->turn++;

    if (creature_is_fainted(foe)) {
        int xp = foe->species->xp_yield * foe->level / 7 + 1;
        printf("%s est K.O. ! %s gagne %d XP.\n", foe->nickname, me->nickname, xp);
        if (!creature_is_fainted(me))
            creature_gain_xp(me, xp);
        b->result = COMBAT_VICTOIRE;
    } else if (creature_is_fainted(me)) {
        printf("%s est K.O. !\n", me->nickname);
        Creature *next = player_first_available(p);
        if (next == NULL)
            b->result = COMBAT_DEFAITE;
        else
            b->player_active = next;
    }
}
