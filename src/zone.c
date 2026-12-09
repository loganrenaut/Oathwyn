#include "pokemon.h"

Creature zone_random_encounter(const Zone *z)
{
    int total = 0;
    for (int i = 0; i < z->nb; i++)
        total += z->table[i].weight;

    int roll = rand() % total;
    int i = 0;
    while (roll >= z->table[i].weight) {
        roll -= z->table[i].weight;
        i++;
    }

    int range = z->table[i].max_level - z->table[i].min_level + 1;
    int level = z->table[i].min_level + rand() % range;
    return creature_create(z->table[i].species, level);
}
