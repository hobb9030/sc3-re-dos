/* SC3.EXE 0x2D7D0-0x2D98F: colonies_free, colony_create. */
#include <stdlib.h>
#include <string.h>
#include "colony.h"

void colonies_free(void)
{
    if (colony_list) {
        free(colony_list);
        colony_list = 0;
        colony_count = 0;
    }
}

struct colony *colony_create(short planet, signed char race, short pop)
{
    struct colony *c;
    int i;
    int off;              /* byte offset into build_table */

    if (++colony_count == 1)
        colony_list = malloc(sizeof(struct colony));
    else
        colony_list = realloc(colony_list, colony_count * sizeof(struct colony));
    c = &colony_list[colony_count - 1];
    memset(c, 0, sizeof(struct colony));
    c->rate[3] = 100;
    c->rate[1] = 100;
    c->rate[0] = 100;
    c->rate[2] = 100;
    c->progress_ship = 0;
    c->progress_store = 0;
    c->progress_build = 0;
    c->progress_research = 0;
    c->eff = 100;
    c->ship_race = race;
    c->a = sub_06171c() % 550 + 24;
    c->b = sub_06171c() % 192 + 264;
    c->material = 0;
    c->ru = 0;
    c->building = 3;
    c->raw = 0;
    c->research = 0;
    c->race = race;
    c->side = race_get_class(race);
    c->stored_object = -1;
    c->pop = pop;
    c->planet = planet;
    off = 0;
    for (i = 0; i < 12; i++) {
        switch (i) {
        case 0:
        case 2:
        case 5:
        case 8:
            c->level[i] = 1;
            break;
        default:
            c->level[i] = 0;
            break;
        }
        c->prio[i] = *(&build_table[0].prio + off);
        off += sizeof(struct build_entry);
    }
    planet_set_flag(planet, 0x10, 1);
    return c;
}
