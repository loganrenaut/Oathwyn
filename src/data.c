#include "demo.h"

/* nom, type, categorie, puissance, precision, pp, statut, chance du statut, priorite */
const Move MOVES[NB_MOVES] = {
    { "Griffe",        OMBRE,  CAT_PHYSIQUE, 40, 100, 35, STATUT_AUCUN,  0, 0 },
    { "Vive-Attaque",  OMBRE,  CAT_PHYSIQUE, 40, 100, 30, STATUT_AUCUN,  0, 1 },
    { "Flammeche",     FEU,    CAT_SPECIALE, 40, 100, 25, STATUT_BRULE, 10, 0 },
    { "Lance-Flammes", FEU,    CAT_SPECIALE, 90, 100, 15, STATUT_BRULE, 10, 0 },
    { "Pistolet a O",  EAU,    CAT_SPECIALE, 40, 100, 25, STATUT_AUCUN,  0, 0 },
    { "Hydrocanon",    EAU,    CAT_SPECIALE, 110, 80,  5, STATUT_AUCUN,  0, 0 },
    { "Fouet Lianes",  PLANTE, CAT_PHYSIQUE, 45, 100, 25, STATUT_AUCUN,  0, 0 },
    { "Poudre Toxik",  PLANTE, CAT_STATUT,    0,  75, 35, STATUT_POISON, 100, 0 },
};

/* id, nom, type, PV, att, def, att spe, def spe, vitesse, capture, xp,
   { {niveau, capacite}, ... }, nombre de capacites, niveau d'evolution, evolution */
const Species SPECIES[NB_SPECIES] = {
    { 1, "Braisillon", FEU,    39, 52, 43, 60, 50, 65, 45, 62,
      { {1, &MOVES[0]}, {1, &MOVES[2]}, {8, &MOVES[1]} }, 3, 16, &SPECIES[1] },
    { 2, "Brasero",    FEU,    58, 64, 58, 80, 65, 80, 45, 142,
      { {1, &MOVES[0]}, {1, &MOVES[2]}, {16, &MOVES[3]} }, 3, 0, NULL },
    { 3, "Gouttelin",  EAU,    44, 48, 65, 50, 64, 43, 45, 63,
      { {1, &MOVES[0]}, {1, &MOVES[4]}, {8, &MOVES[1]} }, 3, 16, &SPECIES[3] },
    { 4, "Marelin",    EAU,    59, 63, 80, 65, 80, 58, 45, 142,
      { {1, &MOVES[0]}, {1, &MOVES[4]}, {16, &MOVES[5]} }, 3, 0, NULL },
    { 5, "Pousselin",  PLANTE, 45, 49, 49, 65, 65, 45, 45, 64,
      { {1, &MOVES[6]}, {1, &MOVES[7]}, {8, &MOVES[1]} }, 3, 0, NULL },
};

/* nom, categorie, puissance (PV rendus ou multiplicateur x10 d'une ball), prix */
const Item ITEMS[NB_ITEMS] = {
    { "Potion",       OBJ_POTION,       20,  300 },
    { "Super Potion", OBJ_SUPER_POTION, 50,  700 },
    { "Antidote",     OBJ_ANTIDOTE,      0,  100 },
    { "Rappel",       OBJ_REVIVRE,      50, 1500 },
    { "Ball",         OBJ_BALL,         10,  200 },
};

/* nom de la zone, { {espece, niveau min, niveau max, poids}, ... }, nombre de lignes */
const Zone ZONE = {
    "Hautes herbes",
    { { &SPECIES[0], 3, 6, 25 }, { &SPECIES[2], 3, 6, 25 }, { &SPECIES[4], 3, 6, 25 },
      { &SPECIES[3], 5, 8, 25 } },
    4
};

const Species *species_by_id(int id)
{
    for (int i = 0; i < NB_SPECIES; i++)
        if (SPECIES[i].id == id)
            return &SPECIES[i];
    return NULL;
}

const Move *move_by_id(int id)
{
    if (id < 0 || id >= NB_MOVES)
        return NULL;
    return &MOVES[id];
}

const Item *item_by_id(int id)
{
    if (id < 0 || id >= NB_ITEMS)
        return NULL;
    return &ITEMS[id];
}
