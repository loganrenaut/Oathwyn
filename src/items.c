#include "pokemon.h"

int item_use_on_creature(Stack *s, Creature *target)
{
    if (s->quantity <= 0)
        return 0;

    ItemKind kind = s->item->kind;
    if (kind == OBJ_POTION || kind == OBJ_SUPER_POTION) {
        if (creature_is_fainted(target) || target->hp == target->hp_max)
            return 0;
        creature_heal(target, s->item->power);
    } else if (kind == OBJ_ANTIDOTE) {
        if (target->status != STATUT_POISON)
            return 0;
        target->status = STATUT_AUCUN;
    } else if (kind == OBJ_REVIVRE) {
        if (!creature_is_fainted(target))
            return 0;
        target->hp = target->hp_max / 2;
    } else {
        return 0;
    }

    s->quantity--;
    return 1;
}

int capture_attempt(const Creature *wild, const Item *ball)
{
    if (ball->kind != OBJ_BALL && ball->kind != OBJ_SUPER_BALL)
        return 0;
    /* plus la creature a peu de PV, plus la chance est grande */
    double chance = (3.0 * wild->hp_max - 2.0 * wild->hp) * wild->species->catch_rate
                    / (3.0 * wild->hp_max);
    return rand() % 256 < (int)chance;
}
