#include "pokemon.h"

int gym_can_enter(const Player *p, const Gym *g)
{
    return p->nb_badges >= g->min_badges;
}

int gym_challenge(Player *p, Gym *g)
{
    if (!gym_can_enter(p, g))
        return 0;

    Battle b;
    battle_start_trainer(&b, p, &g->leader);
    while (b.result == COMBAT_EN_COURS) {
        Action a;
        a.kind = ACTION_ATTAQUE;
        a.index = 0;
        a.target_index = 0;
        battle_turn(&b, a);
    }
    if (b.result != COMBAT_VICTOIRE)
        return 0;

    p->badges[p->nb_badges] = g->badge;
    p->nb_badges++;
    p->money += g->leader.reward_money;
    return 1;
}

int league_unlocked(const Player *p)
{
    return p->nb_badges >= MAX_BADGES;
}
