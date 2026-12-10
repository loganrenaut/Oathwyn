/* pokemon.h : fichier commun à tout le projet.
   Il contient les constantes, les types (enum, struct) et les prototypes
   de toutes les fonctions. Chaque fichier .c l'inclut.
   Le #ifndef / #define / #endif évite qu'il soit lu deux fois. */
#ifndef POKEMON_H
#define POKEMON_H

#include <stdio.h>  /* printf, FILE, fopen... */
#include <stdlib.h>  /* rand, srand, exit */
#include <string.h>  /* memset, strcpy, strcmp */

/* Constantes : tailles maximales des tableaux (pas de malloc, tout est de taille fixe) */
#define MAX_NAME        30  /* longueur max d'un nom */
#define MAX_MOVES        4  /* 4 attaques max par Pokémon */
#define MAX_LEARNSET     8  /* attaques apprenables max par espèce */
#define MAX_TEAM         6  /* 6 Pokémon dans l'équipe */
#define PC_SIZE         60  /* places de stockage (PC) */
#define MAX_BADGES       8  /* 8 badges */
#define MAX_LEVEL      100  /* niveau maximum */
#define NB_TYPES         7  /* 7 types */
#define NB_STACKS       10  /* emplacements dans le sac */

/* Les 7 types. Un enum est une liste de noms qui valent 0, 1, 2...
   (FEU = 0, EAU = 1...). Ces nombres servent d'indices dans le tableau des types. */
typedef enum { FEU, EAU, PLANTE, OMBRE, ELECTRIK, SOL, VOL } Type;

const char *type_name(Type t);  /* texte du type, pour l'affichage (types.c) */

double type_multiplier(Type attacker, Type defender);  /* efficacité : 0, 0.5, 1 ou 2 (types.c) */

/* Statuts : un seul à la fois par Pokémon */
typedef enum { STATUT_AUCUN, STATUT_BRULE, STATUT_POISON, STATUT_PARALYSIE,
               STATUT_SOMMEIL, STATUT_GEL } Status;

/* Catégorie d'une attaque : physique, spéciale, ou statut (pas de dégâts) */
typedef enum { CAT_PHYSIQUE, CAT_SPECIALE, CAT_STATUT } MoveCategory;

/* Move : une attaque en général. Partagée par tous les Pokémon, elle ne change jamais. */
typedef struct {
    const char  *name;  /* nom affiché */
    Type         type;  /* type de l'attaque */
    MoveCategory category;  /* physique / spéciale / statut */
    int          power;  /* puissance (0 pour une attaque de statut) */
    int          accuracy;  /* précision, de 1 à 100 */
    int          pp_max;  /* nombre d'utilisations au départ */
    Status       inflicts;  /* statut infligé (STATUT_AUCUN sinon) */
    int          inflicts_chance;  /* chance d'infliger le statut, en % */
    int          priority;  /* 0 normal, 1 joue avant les autres (ordre du tour) */
} Move;

/* MoveSlot : une attaque chez UN Pokémon précis.
   On sépare Move et MoveSlot car deux Pokémon avec la même attaque n'ont pas les mêmes PP restants. */
typedef struct {
    const Move *move;  /* pointeur vers l'attaque (on ne la copie pas) */
    int         pp;  /* PP restants chez ce Pokémon */
} MoveSlot;

/* Déclaration anticipée : Species contient un pointeur vers une autre Species
   (son évolution). On annonce donc le nom avant de définir la structure. */
typedef struct Species Species;

/* LearnEntry : une attaque apprise à un niveau donné */
typedef struct {
    int         level;  /* niveau d'apprentissage */
    const Move *move;  /* attaque apprise */
} LearnEntry;

/* Species : la fiche d'une espèce. Identique pour tous les Pokémon de cette espèce,
   elle ne change jamais pendant la partie. */
struct Species {
    int          id;  /* numéro unique de l'espèce (1 à 23) */
    const char  *name;  /* nom de l'espèce */
    Type         type;  /* type du Pokémon */
    /* Stats de base : plus elles sont hautes, plus l'espèce est forte */
    int          base_hp, base_attack, base_defense, base_sp_attack,
                 base_sp_defense, base_speed;
    int          catch_rate;  /* 1 à 255 : plus c'est haut, plus la capture est facile */
    int          xp_yield;  /* XP donnée quand on bat cette espèce */
    LearnEntry   learnset[MAX_LEARNSET];  /* attaques que l'espèce apprend, avec le niveau */
    int          nb_learn;  /* combien d'attaques dans la liste */
    int          evolve_level;  /* niveau d'évolution (0 = n'évolue pas) */
    const Species *evolve_into;  /* espèce suivante (NULL s'il n'y en a pas) */
};

/* Creature : UN Pokémon précis (celui du joueur ou un sauvage).
   Elle change pendant la partie (niveau, PV, XP) et pointe vers sa fiche d'espèce. */
typedef struct {
    const Species *species;  /* lien vers sa fiche d'espèce */
    char     nickname[MAX_NAME];  /* surnom (par défaut, le nom de l'espèce) */
    int      level;  /* niveau */
    int      xp;  /* XP accumulée vers le niveau suivant */
    int      hp, hp_max, attack, defense, sp_attack, sp_defense, speed;  /* PV actuels, PV max, et les autres stats calculées */
    MoveSlot moves[MAX_MOVES];  /* ses attaques et leurs PP */
    int      nb_moves;  /* combien d'attaques il connaît */
    Status   status;  /* statut actuel */
    int      status_turns;  /* non utilisé dans cette version */
} Creature;

/* --- creature.c : fonctions sur UN Pokémon --- */
Creature creature_create(const Species *s, int level);  /* fabrique un Pokémon */

void creature_recompute_stats(Creature *c);  /* recalcule les stats selon le niveau */

int  creature_is_fainted(const Creature *c);  /* 1 si K.O. */

int  creature_heal(Creature *c, int amount);  /* rend des PV (sans dépasser le max) */

void creature_full_restore(Creature *c);  /* soin complet : PV, statut, PP */

int  xp_for_next_level(int level);  /* XP nécessaire pour monter de niveau */

int  creature_gain_xp(Creature *c, int amount);  /* ajoute de l'XP, monte de niveau, évolue */

void creature_evolve(Creature *c);  /* change l'espèce */

int  creature_learn_move(Creature *c, const Move *m, int replace_index);  /* apprend une attaque */

/* Les actions possibles pendant un combat */
typedef enum { ACTION_ATTAQUE, ACTION_OBJET, ACTION_CHANGER, ACTION_FUITE,
               ACTION_CAPTURE } ActionKind;

/* Action : ce que le joueur (ou l'ennemi) décide de faire ce tour */
typedef struct {
    ActionKind kind;  /* type d'action */
    int        index;  /* n° de l'attaque, de l'objet ou du Pokémon visé */
    int        target_index;  /* Pokémon ciblé (pour un objet) */
} Action;

/* Les états possibles d'un combat */
typedef enum { COMBAT_EN_COURS, COMBAT_VICTOIRE, COMBAT_DEFAITE, COMBAT_FUITE,
               COMBAT_CAPTURE } BattleResult;

/* --- combat.c : le combat --- */
int  damage_compute(const Creature *attacker, const Creature *defender, const Move *m,
                    int *is_critical);

int  move_hits(const Move *m);  /* 1 si l'attaque touche (précision) */

int  move_use(Creature *attacker, Creature *defender, int move_index);  /* attaque complète */

void status_tick(Creature *c);  /* effets de fin de tour (brûlure, poison) */

int  turn_order_first(const Creature *a, const Creature *b, int move_a, int move_b);  /* 1 si a joue en premier */

/* Déclarations anticipées : Battle a besoin de Player et Trainer, définis plus bas */
typedef struct Player Player;
typedef struct Trainer Trainer;

/* Battle : l'état d'un combat en cours */
typedef struct {
    Player  *player;  /* le joueur */
    Creature *player_active;  /* pointe dans l'équipe du joueur (pas une copie) */
    Creature *enemy_active;  /* pointe sur le sauvage ou sur un Pokémon du dresseur */
    Trainer *trainer;  /* NULL si combat sauvage */
    Creature wild;  /* le Pokémon sauvage est stocké ici */
    int      turn;  /* numéro du tour */
    BattleResult result;  /* état du combat (en cours, victoire...) */
} Battle;

void battle_start_wild(Battle *b, Player *p, Creature wild);  /* démarre un combat sauvage */
void battle_start_trainer(Battle *b, Player *p, Trainer *t);  /* démarre un combat contre un dresseur */

void battle_turn(Battle *b, Action player_action);  /* joue un tour complet */

Action ai_choose_action(const Battle *b);  /* choix de l'ennemi */

int  battle_try_flee(const Battle *b);  /* 1 si la fuite réussit */

/* --- Objets ---
   Types d'objets */
typedef enum { OBJ_POTION, OBJ_SUPER_POTION, OBJ_ANTIDOTE, OBJ_REVIVRE,
               OBJ_BALL, OBJ_SUPER_BALL } ItemKind;

/* Item : un objet en général (partagé, ne change pas) */
typedef struct {
    const char *name;
    ItemKind    kind;  /* sa catégorie */
    int         power;  /* PV rendus (potion), % de PV (Rappel), multiplicateur sur 10 (ball) */
    int         price;  /* prix en $ */
} Item;

/* Stack : un objet du sac avec sa quantité */
typedef struct {
    const Item *item;  /* l'objet */
    int         quantity;  /* combien on en a */
} Stack;

int  item_use_on_creature(Stack *s, Creature *target);  /* utilise un objet sur un Pokémon (items.c) */

int  capture_attempt(const Creature *wild, const Item *ball);  /* tente une capture (items.c) */

/* Player : le joueur */
struct Player {
    char      name[MAX_NAME];  /* nom du joueur */
    Creature  team[MAX_TEAM];  /* équipe (6 Pokémon max) */
    int       nb_team;  /* combien dans l'équipe */
    Creature  pc[PC_SIZE];  /* stockage quand l'équipe est pleine */
    int       nb_pc;
    Stack     bag[NB_STACKS];  /* le sac */
    int       nb_stacks;
    int       money;  /* argent */
    const char *badges[MAX_BADGES];  /* badges gagnés */
    int       nb_badges;
    int       pokedex_seen[256];  /* espèces vues (indexé par l'id de l'espèce) */
    int       pokedex_caught[256];  /* espèces capturées */
};

/* --- player.c : joueur, sac, boutique --- */
int  player_add_creature(Player *p, Creature c);  /* ajoute un Pokémon à l'équipe ou au PC */

Creature *player_first_available(Player *p);  /* premier Pokémon pas K.O. (ou NULL) */

void player_swap(Player *p, int i, int j);  /* échange deux Pokémon de l'équipe */

int  bag_add(Player *p, const Item *it, int n);  /* ajoute des objets au sac */

int  bag_remove(Player *p, const Item *it, int n);  /* retire des objets du sac */

int  shop_buy(Player *p, const Item *it, int n);  /* achète */
int  shop_sell(Player *p, const Item *it, int n);  /* vend */

void center_heal(Player *p);  /* soigne toute l'équipe */

void player_print(FILE *out, const Player *p);  /* affiche l'état du joueur */

/* Trainer : un dresseur avec son équipe */
struct Trainer {
    const char *name;
    Creature    team[MAX_TEAM];
    int         nb_team;
    int         reward_money;  /* argent gagné si on le bat */
    int         defeated;  /* 1 une fois battu */
};

/* Gym : une arène avec son champion */
typedef struct {
    const char *city;
    Type        type;
    Trainer     leader;
    const char *badge;
    int         min_badges;  /* badges nécessaires pour entrer */
} Gym;

/* --- gym.c --- */
int  gym_can_enter(const Player *p, const Gym *g);

int  gym_challenge(Player *p, Gym *g);

int  league_unlocked(const Player *p);

/* Encounter : une espèce possible dans une zone */
typedef struct {
    const Species *species;
    int            min_level, max_level;
    int            weight;  /* poids : probabilité relative (13 = environ 2 fois plus fréquent que 6) */
} Encounter;

/* Zone : un tableau de rencontres possibles */
typedef struct {
    const char *name;
    Encounter   table[10];  /* 10 rencontres au plus */
    int         nb;  /* combien sont utilisées */
} Zone;

/* --- zone.c --- */
Creature zone_random_encounter(const Zone *z);

/* --- save.c : sauvegarde / chargement --- */
int  game_save(const char *path, const Player *p);
int  game_load(const char *path, Player *p);

/* --- data.c : recherche par id --- */
const Species *species_by_id(int id);
const Move    *move_by_id(int id);
const Item    *item_by_id(int id);

#endif  /* fin du #ifndef */
