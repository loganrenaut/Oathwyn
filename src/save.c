#include "demo.h"

int game_save(const char *path, const Player *p)
{
    FILE *f = fopen(path, "w");
    if (f == NULL)
        return 0;

    fprintf(f, "%s %d %d\n", p->name, p->money, p->nb_team);
    for (int i = 0; i < p->nb_team; i++) {
        const Creature *c = &p->team[i];
        fprintf(f, "%d %d %d %d\n", c->species->id, c->level, c->xp, c->hp);
    }
    fclose(f);
    return 1;
}

int game_load(const char *path, Player *p)
{
    FILE *f = fopen(path, "r");
    if (f == NULL)
        return 0;

    memset(p, 0, sizeof *p);
    int nb;
    if (fscanf(f, "%29s %d %d", p->name, &p->money, &nb) != 3) {
        fclose(f);
        return 0;
    }
    for (int i = 0; i < nb; i++) {
        int id, level, xp, hp;
        if (fscanf(f, "%d %d %d %d", &id, &level, &xp, &hp) != 4) {
            fclose(f);
            return 0;
        }
        Creature c = creature_create(species_by_id(id), level);
        c.xp = xp;
        c.hp = hp;
        player_add_creature(p, c);
    }
    bag_add(p, &ITEMS[0], 3);
    bag_add(p, &ITEMS[4], 5);
    fclose(f);
    return 1;
}
