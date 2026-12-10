/* pokemon.h : architecture complète du back end du jeu (aucune interface graphique).
   Ce fichier ne contient QUE les types et les prototypes : à toi (et à ton groupe)
   d'écrire les .c qui vont avec. Chaque fonction a une ligne "à faire" qui dit
   exactement ce qu'elle doit faire.                                                */
#ifndef POKEMON_H
#define POKEMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------- constantes */
#define MAX_NAME        30
#define MAX_MOVES        4     /* une créature connaît 4 capacités au plus        */
#define MAX_LEARNSET     8
#define MAX_TEAM         6
#define PC_SIZE         60     /* boîte de stockage                                */
#define MAX_BADGES       8
#define MAX_LEVEL      100
#define NB_TYPES         4     /* extensible : FEU, EAU, PLANTE, OMBRE...          */
#define NB_STACKS       10

/* -------------------------------------------------------------------- types  */
typedef enum { FEU, EAU, PLANTE, OMBRE } Type;

/* à faire : nom lisible du type ("Feu"...)                                       */
const char *type_name(Type t);
/* à faire : multiplicateur 0, 0.5, 1 ou 2 lu dans le tableau des forces/faiblesses */
double type_multiplier(Type attacker, Type defender);

/* ------------------------------------------------------------------- statuts */
typedef enum { STATUT_AUCUN, STATUT_BRULE, STATUT_POISON, STATUT_PARALYSIE,
               STATUT_SOMMEIL, STATUT_GEL } Status;

/* ------------------------------------------------------------------ capacités*/
typedef enum { CAT_PHYSIQUE, CAT_SPECIALE, CAT_STATUT } MoveCategory;

typedef struct {
    const char  *name;
    Type         type;
    MoveCategory category;
    int          power;        /* 0 pour une capacité de statut                    */
    int          accuracy;     /* 1 à 100                                           */
    int          pp_max;       /* nombre d'utilisations                             */
    Status       inflicts;     /* statut infligé, STATUT_AUCUN sinon                */
    int          inflicts_chance; /* pourcentage                                    */
    int          priority;     /* -1, 0, +1... pour l'ordre du tour                 */
} Move;

typedef struct {
    const Move *move;
    int         pp;            /* PP restants                                       */
} MoveSlot;

/* ------------------------------------------------------------------- espèces */
typedef struct Species Species;

typedef struct {
    int         level;
    const Move *move;
} LearnEntry;

struct Species {
    int          id;
    const char  *name;
    Type         type;
    int          base_hp, base_attack, base_defense, base_sp_attack,
                 base_sp_defense, base_speed;
    int          catch_rate;   /* 1 à 255 : plus c'est haut, plus c'est facile      */
    int          xp_yield;     /* xp donnée quand on la bat                         */
    LearnEntry   learnset[MAX_LEARNSET];
    int          nb_learn;
    int          evolve_level; /* 0 = n'évolue pas                                  */
    const Species *evolve_into;
};

/* ----------------------------------------------------------------- créatures */
typedef struct {
    const Species *species;
    char     nickname[MAX_NAME];
    int      level;
    int      xp;
    int      hp, hp_max, attack, defense, sp_attack, sp_defense, speed;
    MoveSlot moves[MAX_MOVES];
    int      nb_moves;
    Status   status;
    int      status_turns;     /* tours restants (sommeil)                          */
} Creature;

/* à faire : crée une créature de l'espèce donnée au niveau donné, calcule les
   stats à partir des stats de base et du niveau, apprend les capacités du learnset
   jusqu'à ce niveau (les 4 dernières), PV au maximum.                              */
Creature creature_create(const Species *s, int level);
/* à faire : recalcule hp_max, attack... après un changement de niveau              */
void creature_recompute_stats(Creature *c);
/* à faire : 1 si hp == 0                                                          */
int  creature_is_fainted(const Creature *c);
/* à faire : rend des PV sans dépasser hp_max, renvoie les PV réellement rendus     */
int  creature_heal(Creature *c, int amount);
/* à faire : soigne tout (PV, PP, statut) : utilisé au centre Pokémon               */
void creature_full_restore(Creature *c);
/* à faire : xp nécessaire pour passer du niveau n au niveau n+1                    */
int  xp_for_next_level(int level);
/* à faire : ajoute de l'xp, monte de niveau tant que c'est possible, propose les
   nouvelles capacités du learnset, déclenche l'évolution si le niveau est atteint.
   Renvoie le nombre de niveaux gagnés.                                              */
int  creature_gain_xp(Creature *c, int amount);
/* à faire : transforme la créature en son évolution (nouvelle espèce, stats
   recalculées, nom conservé si c'est un surnom)                                    */
void creature_evolve(Creature *c);
/* à faire : remplace la capacité à l'index donné, ou l'ajoute s'il reste de la place */
int  creature_learn_move(Creature *c, const Move *m, int replace_index);

/* ------------------------------------------------------------------ combat   */
typedef enum { ACTION_ATTAQUE, ACTION_OBJET, ACTION_CHANGER, ACTION_FUITE,
               ACTION_CAPTURE } ActionKind;

typedef struct {
    ActionKind kind;
    int        index;          /* capacité, objet ou membre de l'équipe visé        */
    int        target_index;   /* créature ciblée (potion sur l'équipe...)          */
} Action;

typedef enum { COMBAT_EN_COURS, COMBAT_VICTOIRE, COMBAT_DEFAITE, COMBAT_FUITE,
               COMBAT_CAPTURE } BattleResult;

/* à faire : dégâts = ((2*niveau/5 + 2) * puissance * att/def / 50 + 2)
   * multiplicateur de type * bonus de même type (1.5) * critique (1.5, 1 chance
   sur 16) * aléa (0.85 à 1.00). Minimum 1. Renvoie 0 pour une capacité de statut.   */
int  damage_compute(const Creature *attacker, const Creature *defender, const Move *m,
                    int *is_critical);
/* à faire : tire au sort si la capacité touche (précision) */
int  move_hits(const Move *m);
/* à faire : applique une capacité complète : PP, précision, dégâts, statut,
   messages. Renvoie les dégâts infligés.                                            */
int  move_use(Creature *attacker, Creature *defender, int move_index);
/* à faire : effets de début ou de fin de tour : brûlure, poison, sommeil, gel, paralysie */
void status_tick(Creature *c);
/* à faire : qui joue en premier ? priorité de la capacité, puis vitesse, puis hasard */
int  turn_order_first(const Creature *a, const Creature *b, int move_a, int move_b);

typedef struct Player Player;
typedef struct Trainer Trainer;

typedef struct {
    Player  *player;
    Creature *player_active;   /* pointe dans l'équipe du joueur                     */
    Creature *enemy_active;    /* sauvage ou pointe dans l'équipe du dresseur        */
    Trainer *trainer;          /* NULL si combat sauvage                             */
    Creature wild;             /* créature sauvage éventuelle                        */
    int      turn;
    BattleResult result;
} Battle;

/* à faire : prépare un combat sauvage ou contre un dresseur */
void battle_start_wild(Battle *b, Player *p, Creature wild);
void battle_start_trainer(Battle *b, Player *p, Trainer *t);
/* à faire : joue UN tour complet (action du joueur, action de l'ennemi, statuts,
   KO, xp, changement forcé) et met à jour b->result                                */
void battle_turn(Battle *b, Action player_action);
/* à faire : choisit l'action de l'ennemi (capacité qui fait le plus de dégâts, ou
   aléatoire). Renvoie une Action.                                                   */
Action ai_choose_action(const Battle *b);
/* à faire : la fuite réussit selon les vitesses (interdite contre un dresseur)      */
int  battle_try_flee(const Battle *b);

/* ------------------------------------------------------------------ objets   */
typedef enum { OBJ_POTION, OBJ_SUPER_POTION, OBJ_ANTIDOTE, OBJ_REVIVRE,
               OBJ_BALL, OBJ_SUPER_BALL } ItemKind;

typedef struct {
    const char *name;
    ItemKind    kind;
    int         power;         /* PV rendus, ou multiplicateur de capture           */
    int         price;
} Item;

typedef struct {
    const Item *item;
    int         quantity;
} Stack;

/* à faire : utilise une potion ou un objet de soin sur une créature. Refuse si la
   quantité vaut 0 ou si l'objet ne sert à rien. Renvoie 1 si utilisé.              */
int  item_use_on_creature(Stack *s, Creature *target);
/* à faire : probabilité de capture selon les PV restants, le taux de capture de
   l'espèce, la ball et le statut. Renvoie 1 si la créature est capturée.            */
int  capture_attempt(const Creature *wild, const Item *ball);

/* ------------------------------------------------------------------- joueur  */
struct Player {
    char      name[MAX_NAME];
    Creature  team[MAX_TEAM];
    int       nb_team;
    Creature  pc[PC_SIZE];     /* stockage quand l'équipe est pleine                 */
    int       nb_pc;
    Stack     bag[NB_STACKS];
    int       nb_stacks;
    int       money;
    const char *badges[MAX_BADGES];
    int       nb_badges;
    int       pokedex_seen[256];   /* indexé par Species.id                          */
    int       pokedex_caught[256];
};

/* à faire : ajoute une créature à l'équipe, sinon au PC. Renvoie 1 si équipe, 2 si PC,
   0 si tout est plein. Marque l'espèce comme capturée dans le Pokédex.              */
int  player_add_creature(Player *p, Creature c);
/* à faire : premier membre de l'équipe non KO, NULL si toute l'équipe est KO        */
Creature *player_first_available(Player *p);
/* à faire : échange deux membres de l'équipe                                         */
void player_swap(Player *p, int i, int j);
/* à faire : ajoute n objets au sac (crée la pile si besoin)                          */
int  bag_add(Player *p, const Item *it, int n);
/* à faire : retire n objets, renvoie 0 s'il n'y en a pas assez                       */
int  bag_remove(Player *p, const Item *it, int n);
/* à faire : achat et vente dans une boutique                                         */
int  shop_buy(Player *p, const Item *it, int n);
int  shop_sell(Player *p, const Item *it, int n);
/* à faire : centre Pokémon, soigne toute l'équipe                                    */
void center_heal(Player *p);
/* à faire : affiche équipe, sac, argent, badges, Pokédex                              */
void player_print(FILE *out, const Player *p);

/* ----------------------------------------------------------------- dresseurs */
struct Trainer {
    const char *name;
    Creature    team[MAX_TEAM];
    int         nb_team;
    int         reward_money;
    int         defeated;      /* 1 une fois battu                                   */
};

/* ------------------------------------------------------------------- arènes  */
typedef struct {
    const char *city;
    Type        type;
    Trainer     leader;
    const char *badge;
    int         min_badges;    /* badges nécessaires pour entrer                     */
} Gym;

/* à faire : le joueur peut-il défier cette arène ? */
int  gym_can_enter(const Player *p, const Gym *g);
/* à faire : combat contre le champion, badge et argent si victoire, 1 si gagné        */
int  gym_challenge(Player *p, Gym *g);
/* à faire : le joueur a-t-il les 8 badges ? Ligue finale débloquée                    */
int  league_unlocked(const Player *p);

/* ------------------------------------------------------------ rencontres     */
typedef struct {
    const Species *species;
    int            min_level, max_level;
    int            weight;     /* probabilité relative                               */
} Encounter;

typedef struct {
    const char *name;
    Encounter   table[10];
    int         nb;
} Zone;

/* à faire : tire une créature sauvage dans la zone selon les poids et les niveaux     */
Creature zone_random_encounter(const Zone *z);

/* --------------------------------------------------------------- sauvegarde  */
/* à faire : fichier binaire. Attention : les pointeurs (species, move, item) ne
   se sauvegardent pas tels quels. On enregistre des identifiants (id d'espèce,
   index de capacité...) et on retrouve les pointeurs au chargement.                  */
int  game_save(const char *path, const Player *p);
int  game_load(const char *path, Player *p);

/* ------------------------------------------------------------- données       */
/* à faire : tables globales des espèces, capacités, objets, arènes, zones            */
const Species *species_by_id(int id);
const Move    *move_by_id(int id);
const Item    *item_by_id(int id);

#endif
