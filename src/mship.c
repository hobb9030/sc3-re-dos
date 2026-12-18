/* Ships in battle, SC3.EXE 0x46730-0x4694F: ship_add_crew_energy, ship_add_energy,
   ship_add_crew, entity_take_damage, melee_get_player_ships, melee_get_other_ship. */
#include "mship.h"
#include "sprite.h"

extern struct sprite star_sprite;
extern char dat_0a98ac[], dat_0a98c4[];
extern unsigned char explosion_sprites[5];
extern unsigned char *melee_rosters[2][25];
extern short melee_device[2];
extern unsigned short melee_state;
extern char dat_0c1205, melee_abort, link_kind;
extern short link_active;
extern unsigned short dat_0f84da;

void sub_049f30(struct mobj *o);
int sfx_duration_ms(short n);
int sprite_sets_gc(void);
struct mship *melee_launch_next_ship(int side, short lost);
char net_exchange_player_device(char send_first, char one_way);
void sfx_stop(short n);

void melee_object_insert_before(struct mobj *o, struct mobj *next);
void sprite_sets_preload_list(unsigned char *list, int n);
void sfx_prepare_list(short *list, int n);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
char sub_050550(struct mobj *o);
char sub_050700(struct mobj *o);
char interface_is_running(void);
int clear_screen(short color);
void melee_redraw_scene(void);

void ship_update_movement(struct mobj *o);
void ship_update_weapons(struct mobj *o);

void ship_start_explosion(struct mobj *o);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void entity_play_animation(struct mobj *o);
extern short star_x[60], star_y[60];

void sub_061740(int seed);
int sub_06171c(void);
int load_sprite_sequence(struct sprite *s, unsigned id, int count, int repeat);

void ship_add_crew_energy(struct mship *s, signed char crew, signed char energy)
{
    if (s && s->ent) {
        s->crew += crew;
        s->energy += energy;
        melee_draw_player_crew_bar((s->ent->flags & 2) >> 1);
    }
}

char ship_add_energy(struct mship *s, signed char e)
{
    char ok;

    ok = 1;
    if (e >= 0) {
        if (s->energy + e > s->max_energy)
            e = s->max_energy - s->energy;
    } else if (-e > s->energy) {
        ok = 0;
    }
    if (!ok) {
        s->flags |= 0x20;
    } else {
        s->flags &= ~0x20;
        ship_add_crew_energy(s, 0, e);
        s->regen_wait = s->regen_reload;
    }
    return ok;
}

char ship_add_crew(struct mship *s, signed char c)
{
    char ok;

    ok = 1;
    if (c > 0) {
        if (s->crew + c > s->max_crew)
            c = s->max_crew - s->crew;
    } else if (c < 0) {
        if (s->crew <= -c) {
            c = -s->crew;
            ok = 0;
        }
    }
    ship_add_crew_energy(s, c, 0);
    return ok;
}

void entity_take_damage(struct mobj *o, signed char dmg)
{
    if (o->flags & 4) {
        if (!ship_add_crew(o->owner, -dmg)) {
            o->life = 0;
            o->flags |= 0x40;
        }
        return;
    }
    if (o->mass > 100)
        return;
    if (dmg < o->hp) {
        o->hp -= dmg;
    } else {
        o->hp = 0;
        o->life = 0;
        o->flags |= 0x40;
    }
}

void melee_get_player_ships(struct mobj **a, struct mobj **b)
{
    struct mobj *o;

    *a = 0;
    *b = 0;
    for (o = melee_object_first(); o; o = o ? o->next : 0) {
        if (o->flags & 4) {
            if ((o->flags & 2) >> 1)
                *b = o;
            else
                *a = o;
        }
    }
}

struct mobj *melee_get_other_ship(struct mobj *s)
{
    struct mobj *o;

    for (o = melee_object_first(); o; o = o ? o->next : 0)
        if ((o->flags & 4) && o != s && o->owner->crew)
            return o;
    return 0;
}
