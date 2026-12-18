/* Colonies, SC3.EXE 0x2DC70-0x2E20F: the stored artifact, the shipyard, RU, collecting RU,
   research and the stored artifact at the orbited planet, the costs of the actions, the
   statistics of the galaxy map, dividing the population between the actions, the
   production step of all colonies. */
#include <stdlib.h>
#include <string.h>
#include "colony.h"

void colony_store_object(short planet, signed char object)
{
    struct colony *c;

    c = colony_find(planet);
    if (c) {
        c->progress_store = 0;
        c->stored_object = object;
    }
}

char colony_has_facility(short planet)
{
    struct colony *c;

    c = colony_find(planet);
    if (c && c->side == 0 && c->level[11] > 0)
        return 1;
    return 0;
}

int colony_get_production(short planet)
{
    struct colony *c;

    c = colony_find(planet);
    if (c)
        return c->ru;
    return 0;
}

void colony_sub_production(short planet, int n)
{
    struct colony *c;

    c = colony_find(planet);
    if (c)
        c->ru -= n;
}

void colony_add_production(short planet, int n)
{
    struct colony *c;

    c = colony_find(planet);
    if (c)
        c->ru += n;
}

void colony_collect_ru(void)
{
    struct colony *c;

    c = colony_find(orbit_planet);
    if (c && c->side == 0 && c->ru > 0) {
        resource_pool_add(c->ru);
        c->ru = 0;
    }
}

void colony_collect_research(void)
{
    struct colony *c;

    c = colony_find(orbit_planet);
    if (c && c->side == 0 && c->research > 0) {
        research_points_add(c->research);
        c->research = 0;
        play_sfx(0xF1A, 1, 0);
    }
}

void colony_collect_stored_object(void)
{
    struct colony *c;

    c = colony_find(orbit_planet);
    if (c && c->side == 0 && c->stored_object != (signed char)-1 && object_test_flag(c->stored_object, 0x20)) {
        object_consume(c->stored_object);
        c->stored_object = -1;
        play_sfx(0xF1A, 1, 0);
    }
}

int colony_apply_rate7(short planet)
{
    struct colony *c;

    c = colony_find(planet);
    if (c)
        return build_action_cost(7, c->level[7]);
    return 0;
}

int colony_apply_rate0(short planet)
{
    struct colony *c;

    c = colony_find(planet);
    if (c)
        return build_action_cost(0, c->level[0]);
    return 0;
}

struct colony_stats *galaxy_stats_build(void)
{
    struct colony_stats *s;
    int i;
    short sys, d;
    signed char race;
    struct col_digsite *ds;

    s = malloc(sizeof(struct colony_stats));
    if (s) {
        memset(s, 0, sizeof(struct colony_stats));
        for (i = 0; i < colony_count; i++) {
            race = colony_list[i].race;
            if (race > (signed char)-1) {
                sys = planet_get_system(colony_list[i].planet);
                switch (colony_list[i].side) {
                case 0:
                    s->n[2][sys][race]++;
                    s->ru[2][sys] += colony_list[i].ru;
                    break;
                case 1:
                    s->n[1][sys][race]++;
                    s->ru[1][sys] += colony_list[i].ru;
                    break;
                case 2:
                    s->n[0][sys][race]++;
                    s->ru[0][sys] += colony_list[i].ru;
                    break;
                }
                if (colony_list[i].stored_object != (signed char)-1)
                    s->objects[sys]++;
            }
        }
        for (d = 0; d < digsite_capacity(); d++) {
            ds = digsite_get(d);
            if (ds && (ds->flags & (unsigned short)2) && ds->object != (signed char)-1)
                s->objects[(short)planet_get_system(ds->planet)]++;
        }
    }
    return s;
}

int colony_build_cost(struct colony *c, unsigned char k)
{
    if (k == 2 && c->building == -1 || k == 9 && c->stored_object == (signed char)-1)
        return 0;
    return build_action_cost(k, c->level[k]);
}

int build_action_cost(unsigned char k, unsigned char level)
{
    if (level == 0 && k != 4 && k != 7)
        return 0;
    return build_table[k].base + level * build_table[k].step;
}

void colony_apportion_points(struct colony *c, int *points)
{
    int i, total, excess, sum2, cost, v;

    total = 0;
    sum2 = 0;
    for (i = 0; i < 12; i++)
        total += c->prio[i];
    if (total == 0)
        total = 1;
    excess = 0;
    for (i = 0; i < 12; i++) {
        cost = colony_build_cost(c, i);
        v = c->pop * c->prio[i] / total;
        if (v > cost) {
            excess += v - cost;
            points[i] = cost;
        } else {
            points[i] = v;
        }
    }
    for (i = 0; i < 12; i++)
        if (colony_build_cost(c, i) > points[i])
            sum2 += c->prio[i];
    if (sum2 == 0)
        sum2 = 1;
    if (excess > 0) {
        for (i = 0; i < 12; i++) {
            cost = colony_build_cost(c, i);
            if (cost > points[i]) {
                v = c->prio[i] * excess / sum2 + points[i];
                if (v > cost)
                    points[i] = cost;
                else
                    points[i] = v;
            }
        }
    }
}

void production_advance(void)
{
    int i;

    colony_dt = (world_time - colony_time) * 100 / 1500;
    colony_time = world_time;
    for (i = 0; i < colony_count; i++)
        if (colony_list[i].planet != -1)
            colony_production_tick(&colony_list[i]);
    colony_phase++;
    colony_phase %= 4;
}
