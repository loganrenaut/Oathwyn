#include "pokemon.h"

const char *type_name(Type t)
{
    if (t == FEU)
        return "Feu";
    if (t == EAU)
        return "Eau";
    if (t == PLANTE)
        return "Plante";
    return "Ombre";
}

double type_multiplier(Type attacker, Type defender)
{
    /* ligne = type de l'attaque, colonne = type du defenseur : FEU, EAU, PLANTE, OMBRE */
    double table[NB_TYPES][NB_TYPES] = {
        { 0.5, 0.5, 2.0, 1.0 },
        { 2.0, 0.5, 0.5, 1.0 },
        { 0.5, 2.0, 0.5, 1.0 },
        { 1.0, 1.0, 1.0, 1.0 },
    };
    return table[attacker][defender];
}
