#include "pokemon.h"

int player_add_creature(Player *p, Creature c)
{
    p->pokedex_seen[c.species->id] = 1;
    p->pokedex_caught[c.species->id] = 1;
    if (p->nb_team < MAX_TEAM) {
        p->team[p->nb_team] = c;
        p->nb_team++;
        return 1;
    }
    if (p->nb_pc < PC_SIZE) {
        p->pc[p->nb_pc] = c;
        p->nb_pc++;
        return 2;
    }
    return 0;
}

Creature *player_first_available(Player *p)
{
    for (int i = 0; i < p->nb_team; i++)
        if (!creature_is_fainted(&p->team[i]))
            return &p->team[i];
    return NULL;
}

void player_swap(Player *p, int i, int j)
{
    Creature tmp = p->team[i];
    p->team[i] = p->team[j];
    p->team[j] = tmp;
}

int bag_add(Player *p, const Item *it, int n)
{
    for (int i = 0; i < p->nb_stacks; i++) {
        if (p->bag[i].item == it) {
            p->bag[i].quantity += n;
            return 1;
        }
    }
    if (p->nb_stacks >= NB_STACKS)
        return 0;
    p->bag[p->nb_stacks].item = it;
    p->bag[p->nb_stacks].quantity = n;
    p->nb_stacks++;
    return 1;
}

int bag_remove(Player *p, const Item *it, int n)
{
    for (int i = 0; i < p->nb_stacks; i++) {
        if (p->bag[i].item == it) {
            if (p->bag[i].quantity < n)
                return 0;
            p->bag[i].quantity -= n;
            return 1;
        }
    }
    return 0;
}

int shop_buy(Player *p, const Item *it, int n)
{
    if (p->money < it->price * n)
        return 0;
    if (!bag_add(p, it, n))
        return 0;
    p->money -= it->price * n;
    return 1;
}

int shop_sell(Player *p, const Item *it, int n)
{
    if (!bag_remove(p, it, n))
        return 0;
    p->money += it->price / 2 * n;
    return 1;
}

void center_heal(Player *p)
{
    for (int i = 0; i < p->nb_team; i++)
        creature_full_restore(&p->team[i]);
}

void player_print(FILE *out, const Player *p)
{
    fprintf(out, "\n%s : %d $\n", p->name, p->money);
    fprintf(out, "Equipe :\n");
    for (int i = 0; i < p->nb_team; i++)
        fprintf(out, "  %d. %s Niv.%d PV %d/%d\n", i + 1, p->team[i].nickname,
                p->team[i].level, p->team[i].hp, p->team[i].hp_max);
    fprintf(out, "Sac :\n");
    for (int i = 0; i < p->nb_stacks; i++)
        fprintf(out, "  %s x%d\n", p->bag[i].item->name, p->bag[i].quantity);
    fprintf(out, "Badges : %d\n", p->nb_badges);
}
