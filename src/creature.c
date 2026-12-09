#include "pokemon.h"

Creature creature_create(const Species *s, int level)
{
    Creature c;
    memset(&c, 0, sizeof c);
    c.species = s;
    strcpy(c.nickname, s->name);
    c.level = level;
    creature_recompute_stats(&c);
    c.hp = c.hp_max;
    for (int i = 0; i < s->nb_learn; i++) {
        if (s->learnset[i].level <= level && c.nb_moves < MAX_MOVES) {
            c.moves[c.nb_moves].move = s->learnset[i].move;
            c.moves[c.nb_moves].pp = s->learnset[i].move->pp_max;
            c.nb_moves++;
        }
    }
    return c;
}

void creature_recompute_stats(Creature *c)
{
    const Species *s = c->species;
    int old_max = c->hp_max;
    c->hp_max = 2 * s->base_hp * c->level / 100 + c->level + 10;
    c->attack = 2 * s->base_attack * c->level / 100 + 5;
    c->defense = 2 * s->base_defense * c->level / 100 + 5;
    c->sp_attack = 2 * s->base_sp_attack * c->level / 100 + 5;
    c->sp_defense = 2 * s->base_sp_defense * c->level / 100 + 5;
    c->speed = 2 * s->base_speed * c->level / 100 + 5;
    if (c->hp > 0)
        c->hp = c->hp + c->hp_max - old_max;
}

int creature_is_fainted(const Creature *c)
{
    return c->hp <= 0;
}

int creature_heal(Creature *c, int amount)
{
    int before = c->hp;
    c->hp = c->hp + amount;
    if (c->hp > c->hp_max)
        c->hp = c->hp_max;
    return c->hp - before;
}

void creature_full_restore(Creature *c)
{
    c->hp = c->hp_max;
    c->status = STATUT_AUCUN;
    for (int i = 0; i < c->nb_moves; i++)
        c->moves[i].pp = c->moves[i].move->pp_max;
}

int xp_for_next_level(int level)
{
    return level * level + 10;
}

int creature_gain_xp(Creature *c, int amount)
{
    int levels = 0;
    c->xp = c->xp + amount;
    while (c->level < MAX_LEVEL && c->xp >= xp_for_next_level(c->level)) {
        c->xp = c->xp - xp_for_next_level(c->level);
        c->level++;
        levels++;
        creature_recompute_stats(c);
        printf("%s passe au niveau %d !\n", c->nickname, c->level);
        if (c->species->evolve_into != NULL && c->level >= c->species->evolve_level)
            creature_evolve(c);
    }
    return levels;
}

void creature_evolve(Creature *c)
{
    const Species *next = c->species->evolve_into;
    if (strcmp(c->nickname, c->species->name) == 0)
        strcpy(c->nickname, next->name);
    c->species = next;
    creature_recompute_stats(c);
    printf("%s evolue !\n", c->nickname);
}

int creature_learn_move(Creature *c, const Move *m, int replace_index)
{
    if (c->nb_moves < MAX_MOVES) {
        c->moves[c->nb_moves].move = m;
        c->moves[c->nb_moves].pp = m->pp_max;
        c->nb_moves++;
        return 1;
    }
    if (replace_index >= 0 && replace_index < MAX_MOVES) {
        c->moves[replace_index].move = m;
        c->moves[replace_index].pp = m->pp_max;
        return 1;
    }
    return 0;
}
