#include "demo.h"

const Move MOVES[NB_MOVES] = {
    { "Griffe",         OMBRE,    CAT_PHYSIQUE,   40, 100, 35, STATUT_AUCUN,      0,  0 },
    { "Vive-Attaque",   OMBRE,    CAT_PHYSIQUE,   40, 100, 30, STATUT_AUCUN,      0,  1 },
    { "Flammeche",      FEU,      CAT_SPECIALE,   40, 100, 25, STATUT_BRULE,     10,  0 },
    { "Lance-Flammes",  FEU,      CAT_SPECIALE,   90, 100, 15, STATUT_BRULE,     10,  0 },
    { "Deflagration",   FEU,      CAT_SPECIALE,  110,  85,  5, STATUT_BRULE,     30,  0 },
    { "Pistolet a O",   EAU,      CAT_SPECIALE,   40, 100, 25, STATUT_AUCUN,      0,  0 },
    { "Surf",           EAU,      CAT_SPECIALE,   90, 100, 15, STATUT_AUCUN,      0,  0 },
    { "Hydrocanon",     EAU,      CAT_SPECIALE,  110,  80,  5, STATUT_AUCUN,      0,  0 },
    { "Fouet Lianes",   PLANTE,   CAT_PHYSIQUE,   45, 100, 25, STATUT_AUCUN,      0,  0 },
    { "Tranch'Herbe",   PLANTE,   CAT_PHYSIQUE,   55,  95, 25, STATUT_AUCUN,      0,  0 },
    { "Lance-Soleil",   PLANTE,   CAT_SPECIALE,  120, 100, 10, STATUT_AUCUN,      0,  0 },
    { "Poudre Toxik",   PLANTE,   CAT_STATUT,      0,  75, 35, STATUT_POISON,   100,  0 },
    { "Eclair",         ELECTRIK, CAT_SPECIALE,   40, 100, 30, STATUT_PARALYSIE, 10,  0 },
    { "Tonnerre",       ELECTRIK, CAT_SPECIALE,   90, 100, 15, STATUT_PARALYSIE, 10,  0 },
    { "Cage-Eclair",    ELECTRIK, CAT_STATUT,      0,  90, 20, STATUT_PARALYSIE,100,  0 },
    { "Fatal-Foudre",   ELECTRIK, CAT_SPECIALE,  110,  70, 10, STATUT_PARALYSIE, 30,  0 },
    { "Tir de Boue",    SOL,      CAT_SPECIALE,   55,  95, 15, STATUT_AUCUN,      0,  0 },
    { "Seisme",         SOL,      CAT_PHYSIQUE,  100, 100, 10, STATUT_AUCUN,      0,  0 },
    { "Tunnel",         SOL,      CAT_PHYSIQUE,   80, 100, 10, STATUT_AUCUN,      0,  0 },
    { "Picpic",         VOL,      CAT_PHYSIQUE,   35, 100, 35, STATUT_AUCUN,      0,  0 },
    { "Cru-Aile",       VOL,      CAT_PHYSIQUE,   60, 100, 35, STATUT_AUCUN,      0,  0 },
    { "Rapace",         VOL,      CAT_PHYSIQUE,  120, 100, 15, STATUT_AUCUN,      0,  0 },
    { "Tornade",        VOL,      CAT_SPECIALE,   40, 100, 35, STATUT_AUCUN,      0,  0 },
    { "Ball'Ombre",     OMBRE,    CAT_SPECIALE,   80, 100, 15, STATUT_AUCUN,      0,  0 },
    { "Hypnose",        OMBRE,    CAT_STATUT,      0,  60, 20, STATUT_SOMMEIL,  100,  0 },
    { "Tenebres",       OMBRE,    CAT_PHYSIQUE,   70, 100, 15, STATUT_AUCUN,      0,  0 },
    { "Plaquage",       OMBRE,    CAT_PHYSIQUE,   85, 100, 15, STATUT_PARALYSIE,  30,  0 },
};

const Species SPECIES[NB_SPECIES] = {
    {  1, "Braisillon",  FEU,      39,  52,  43,  60,  50,  65,  45,  62,
       { {1, &MOVES[0]}, {1, &MOVES[2]}, {8, &MOVES[1]}, {20, &MOVES[3]} }, 4, 16, &SPECIES[1] },
    {  2, "Brasero",     FEU,      58,  64,  58,  80,  65,  80,  45, 142,
       { {1, &MOVES[0]}, {1, &MOVES[2]}, {8, &MOVES[1]}, {16, &MOVES[3]}, {26, &MOVES[18]} }, 5, 36, &SPECIES[2] },
    {  3, "Pyrolion",    FEU,      78,  84,  78, 109,  85, 100,  45, 240,
       { {1, &MOVES[0]}, {1, &MOVES[3]}, {1, &MOVES[2]}, {8, &MOVES[1]}, {36, &MOVES[4]}, {42, &MOVES[21]} }, 6, 0, NULL },
    {  4, "Gouttelin",   EAU,      44,  48,  65,  50,  64,  43,  45,  63,
       { {1, &MOVES[0]}, {1, &MOVES[5]}, {8, &MOVES[1]}, {20, &MOVES[6]} }, 4, 16, &SPECIES[4] },
    {  5, "Marelin",     EAU,      59,  63,  80,  65,  80,  58,  45, 142,
       { {1, &MOVES[0]}, {1, &MOVES[5]}, {8, &MOVES[1]}, {16, &MOVES[6]}, {28, &MOVES[16]} }, 5, 36, &SPECIES[5] },
    {  6, "Oceanor",     EAU,      79,  83, 100,  85, 105,  78,  45, 239,
       { {1, &MOVES[5]}, {1, &MOVES[6]}, {8, &MOVES[1]}, {36, &MOVES[7]}, {44, &MOVES[17]} }, 5, 0, NULL },
    {  7, "Pousselin",   PLANTE,   45,  49,  49,  65,  65,  45,  45,  64,
       { {1, &MOVES[8]}, {1, &MOVES[11]}, {10, &MOVES[9]}, {20, &MOVES[1]} }, 4, 16, &SPECIES[7] },
    {  8, "Feuillard",   PLANTE,   60,  62,  63,  80,  80,  60,  45, 142,
       { {1, &MOVES[8]}, {1, &MOVES[11]}, {10, &MOVES[9]}, {16, &MOVES[1]}, {28, &MOVES[18]} }, 5, 36, &SPECIES[8] },
    {  9, "Sylvandor",   PLANTE,   80,  82,  83, 100, 100,  80,  45, 236,
       { {1, &MOVES[8]}, {1, &MOVES[9]}, {1, &MOVES[11]}, {36, &MOVES[10]}, {44, &MOVES[17]} }, 5, 0, NULL },
    { 10, "Ombrelin",    OMBRE,    40,  45,  40,  50,  40,  60, 120,  50,
       { {1, &MOVES[0]}, {1, &MOVES[1]}, {6, &MOVES[24]}, {20, &MOVES[23]} }, 4, 20, &SPECIES[10] },
    { 11, "Spectrelin",  OMBRE,    55,  60,  55,  75,  60,  75,  90, 110,
       { {1, &MOVES[0]}, {1, &MOVES[1]}, {6, &MOVES[24]}, {20, &MOVES[23]}, {30, &MOVES[26]} }, 5, 40, &SPECIES[11] },
    { 12, "Tenebrion",   OMBRE,    75,  85,  70, 105,  80,  95,  45, 200,
       { {1, &MOVES[23]}, {1, &MOVES[24]}, {1, &MOVES[26]}, {40, &MOVES[25]} }, 4, 0, NULL },
    { 13, "Etincelin",   ELECTRIK, 35,  55,  30,  50,  40,  90, 190,  60,
       { {1, &MOVES[12]}, {1, &MOVES[1]}, {8, &MOVES[14]}, {22, &MOVES[13]} }, 4, 18, &SPECIES[13] },
    { 14, "Voltaire",    ELECTRIK, 60,  90,  55,  90,  80, 110,  75, 122,
       { {1, &MOVES[12]}, {1, &MOVES[1]}, {8, &MOVES[14]}, {18, &MOVES[13]}, {30, &MOVES[22]} }, 5, 38, &SPECIES[14] },
    { 15, "Foudroyant",  ELECTRIK, 80, 110,  70, 115,  90, 130,  45, 215,
       { {1, &MOVES[13]}, {1, &MOVES[14]}, {1, &MOVES[1]}, {38, &MOVES[15]}, {44, &MOVES[20]} }, 5, 0, NULL },
    { 16, "Cailloutin",  SOL,      40,  80, 100,  30,  30,  20, 255,  60,
       { {1, &MOVES[0]}, {1, &MOVES[16]}, {10, &MOVES[18]}, {24, &MOVES[17]} }, 4, 20, &SPECIES[16] },
    { 17, "Rocalor",     SOL,      55,  95, 115,  45,  45,  35, 120, 130,
       { {1, &MOVES[0]}, {1, &MOVES[16]}, {10, &MOVES[18]}, {20, &MOVES[17]} }, 4, 40, &SPECIES[17] },
    { 18, "Terrakor",    SOL,      80, 120, 130,  55,  65,  45,  45, 210,
       { {1, &MOVES[16]}, {1, &MOVES[17]}, {1, &MOVES[18]}, {40, &MOVES[26]} }, 4, 0, NULL },
    { 19, "Plumette",    VOL,      40,  45,  40,  35,  35,  56, 255,  50,
       { {1, &MOVES[19]}, {1, &MOVES[22]}, {8, &MOVES[1]}, {20, &MOVES[20]} }, 4, 16, &SPECIES[19] },
    { 20, "Aigrelin",    VOL,      63,  60,  55,  50,  50,  71, 120, 122,
       { {1, &MOVES[19]}, {1, &MOVES[22]}, {8, &MOVES[1]}, {16, &MOVES[20]} }, 4, 36, &SPECIES[20] },
    { 21, "Rapacier",    VOL,      83,  80,  75,  70,  70, 101,  45, 216,
       { {1, &MOVES[20]}, {1, &MOVES[22]}, {8, &MOVES[1]}, {36, &MOVES[21]}, {44, &MOVES[7]} }, 5, 0, NULL },
    { 22, "Lucioline",   ELECTRIK, 50,  60,  50,  80,  60,  70, 100, 100,
       { {1, &MOVES[12]}, {1, &MOVES[13]}, {8, &MOVES[1]}, {30, &MOVES[15]} }, 4, 0, NULL },
    { 23, "Granitor",    SOL,      90, 100, 110,  40,  50,  30,  60, 150,
       { {1, &MOVES[0]}, {1, &MOVES[17]}, {1, &MOVES[18]}, {10, &MOVES[26]} }, 4, 0, NULL },
};

const Item ITEMS[NB_ITEMS] = {
    { "Potion",       OBJ_POTION,        20,  300 },
    { "Super Potion", OBJ_SUPER_POTION,  50,  700 },
    { "Hyper Potion", OBJ_POTION,       120, 1200 },
    { "Antidote",     OBJ_ANTIDOTE,       0,  100 },
    { "Rappel",       OBJ_REVIVRE,       50, 1500 },
    { "Ball",         OBJ_BALL,          10,  200 },
    { "Super Ball",   OBJ_SUPER_BALL,    15,  600 },
};

const Zone ZONE = {
    "Hautes herbes",
    { { &SPECIES[0], 3, 7, 13 }, { &SPECIES[3], 3, 7, 13 }, { &SPECIES[6], 3, 7, 13 },
      { &SPECIES[9], 3, 7, 13 }, { &SPECIES[12], 3, 7, 13 }, { &SPECIES[15], 3, 7, 13 },
      { &SPECIES[18], 3, 7, 10 }, { &SPECIES[21], 3, 7, 6 }, { &SPECIES[22], 3, 7, 6 } },
    9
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
