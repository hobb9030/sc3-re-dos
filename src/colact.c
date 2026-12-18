/* Colonies, SC3.EXE 0x2E210-0x2E86F: colony_production_tick, colony_run_action (the jump table
   of colony_run_action follows colony_production_tick, so they go together; three comparisons
   written `c->planet == orbit_planet`, not the other way round). */
#include <stdlib.h>
#include <string.h>
#include "colony.h"

void colony_production_tick(struct colony *c)
{
    int points[12];
    int i, cap;

    colony_apportion_points(c, points);
    for (i = 0; i < 12; i++)
        colony_run_action(c, points, colony_schedule[colony_phase][i]);
    c->growth += colony_dt;
    if (c->growth > 10000) {
        if ((unsigned)melee_rand(0) / 330 < c->rate[0] * 5 / 100) {
            c->growth = 0;
            cap = colony_build_cost(c, 0);
            c->pop++;
            if (c->pop > cap)
                c->pop = cap;
        }
    }
}

void colony_run_action(struct colony *c, int *points, int action)
{
    int v, crew, f, b;

    switch (action) {
    case 5:
        v = points[5] * 8 * colony_dt / 100 * c->eff / 100 * c->rate[0] / 100 * planet_get_x(c->planet) / 0x4000;
        c->raw += v;
        if (c->raw > 100000)
            c->raw = 100000;
        break;
    case 8:
        v = points[8] * 8 * c->eff / 100 * c->rate[0] / 100 * colony_dt / 100;
        if (v > c->raw)
            v = c->raw;
        c->raw -= v;
        c->material += v;
        v = colony_build_cost(c, 7);
        if (c->material > v)
            c->material = v;
        break;
    case 3:
        if (c->level[3] == 0)
            break;
        v = points[3] * 8 * c->eff / 100 * c->rate[0] / 100 * colony_dt / 100;
        if (v > c->raw)
            v = c->raw;
        c->raw -= v;
        c->ru += v / 30;
        if (orbit_planet == c->planet) {
            colony_collect_ru();
        } else {
            v = colony_build_cost(c, 4);
            if (c->ru > v)
                c->ru = v;
        }
        break;
    case 2:
        if (c->building == -1)
            break;
        v = points[2] * 6 * c->eff / 100 * c->rate[0] / 100 * c->rate[1] / 100 * colony_dt / 100;
        if (v > c->material)
            v = c->material;
        c->material -= v;
        c->progress_build += v * 5;
        if (c->progress_build <= 100000)
            break;
        c->progress_build = 0;
        b = c->building;
        if (c->level[b] < build_table[b].max) {
            switch (c->building) {
            case 2:
                c->level[2] = ++c->level[1];
                break;
            case 11:
                if (c->level[10] == 0)
                    ui_post_event(0x4000, 8);
                c->level[10] = ++c->level[11];
                break;
            default:
                c->level[c->building]++;
                break;
            }
            if (c->planet == orbit_planet && interface_is_mode(4))
                ui_post_event(0x40, c->building);
        }
        c->building = colony_pick_action(c);
        break;
    case 6:
        v = points[6] * 7 * c->eff / 100 * c->rate[0] / 100 * colony_dt / 100;
        if (v > c->material)
            v = c->material;
        c->material -= v;
        c->progress_research += v * 5;
        if (c->progress_research <= 100000)
            break;
        c->progress_research = 0;
        c->research++;
        if (c->planet == orbit_planet)
            colony_collect_research();
        break;
    case 11:
        if (c->level[11] == 0)
            break;
        if (c->progress_ship < 100000) {
            v = points[11] * 15 * c->eff / 100 * c->rate[0] / 100 * c->rate[3] / 100 * colony_dt / 100;
            if (v > c->material)
                v = c->material;
            c->material -= v;
            c->progress_ship += v / 5;
        }
        if (c->progress_ship < 100000)
            break;
        c->progress_ship = 100000;
        crew = res_dispatch(c->ship_race, 0);
        if (c->ship_race == (signed char)0x17)
            crew /= 2;
        if (crew >= c->pop / 2)
            break;
        c->progress_ship = 0;
        if (colony_hook && colony_hook(c))
            break;
        f = fleet_get_or_create(c->planet, c->side);
        c->pop -= crew / 2;
        if (c->planet == orbit_planet)
            play_sfx(0xF1B, 1, 0);
        fleet_add_ship(f, c->ship_race, crew);
        system_view_refresh_fleet_window(f);
        break;
    case 9:
        if (c->stored_object == (signed char)-1)
            break;
        if (c->progress_store >= 100000)
            break;
        v = points[9] * 10 * c->eff / 100 * c->rate[0] / 100 * c->rate[2] / 100 * colony_dt / 100;
        if (v > c->material)
            v = c->material;
        c->material -= v;
        c->progress_store += v * 10;
        if (c->progress_store < 100000)
            break;
        c->progress_store = 100000;
        object_set_flag(c->stored_object, 0x20, 1);
        if (c->planet == orbit_planet)
            colony_collect_stored_object();
        break;
    }
}
