/* Ships in battle, SC3.EXE 0x47490-0x4796F: ship_death_sequence, ship_start_explosion,
   melee_spawn_ship, melee_starfield_init, melee_starfield_free. */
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
char ship_add_energy(struct mship *s, signed char e);
struct mobj *melee_get_other_ship(struct mobj *s);
void ship_spawn_explosion(struct mobj *o);

void ship_death_sequence(struct mobj *o)
{
    short t;
    struct mship *s;
    struct mobj *p;

    s = o->owner;
    if (!s)
        return;
    if (o->flags & 4) {
        if ((s->special_wait = s->crew) != 0)
            s->crew = 0;
        music_stop(-2);
        o->wait = o->flags & 3;
        t = 1;
        for (p = melee_object_first(); p; p = p ? p->next : 0) {
            if (s == p->owner) {
                p->owner = 0;
                if (!(p->flags & 0x4000) || p->update != sub_049f30) {
                    entity_set_class(p, 0);
                    p->f4c = 0;
                    p->life = 0;
                    p->flags = 0x450;
                    p->update = 0;
                    p->commit = 0;
                    p->on_death = 0;
                    p->hit = 0;
                }
            }
            if (p->owner && (SHIP_STATE(p->owner) & 0x200)) {
                t = sfx_duration_ms(p->owner->death_sfx) * 25 / 1000;
                play_sfx(p->owner->death_sfx, 1, 0);
                p->owner->flags2 &= ~2;
            }
        }
        o->on_death = ship_death_sequence;
        o->owner = s;
        o->life = t + 12;
    }
    if (o->life) {
        o->flags &= ~0x10;
        return;
    }
    dat_0c1205 = 1;
    o->owner = 0;
    entity_set_class(o, 0);
    o->f4c = 0;
    sprite_sets_gc();
    if (melee_launch_next_ship(o->wait, 1)) {
        if (link_active)
            net_exchange_player_device(link_kind == (char)3 ? dat_0f84da == 0 : dat_0f84da, 0);
        if (melee_get_other_ship(o)) {
            sfx_stop(-2);
            melee_play_battle_music();
        }
    } else {
        melee_abort = 1;
    }
}

void ship_start_explosion(struct mobj *o)
{
    struct mobj *other;

    music_stop(-2);
    other = melee_get_other_ship(o);
    if (other && other->owner)
        other->owner->flags2 |= 2;
    o->owner->flags2 &= ~2;
    ship_add_energy(o->owner, -o->owner->energy);
    o->life = 0x24;
    o->update = ship_spawn_explosion;
    o->commit = 0;
    o->on_death = ship_death_sequence;
    o->f43 = 0;
    o->flags &= ~0x450;
    o->flags |= 0x440;
    vec_zero(&o->vel);
    play_sfx(0xE7A, 1, 0);
}

struct mobj *melee_spawn_ship(struct mship *s, unsigned short player)
{
    struct mobj *o;
    unsigned char *r;

    s->keys = 0;
    s->regen_wait = 0;
    s->weapon_wait = 0;
    s->special_wait = 0;
    o = melee_object_new(s->name);
    melee_object_insert_before(o, melee_object_first());
    sprite_sets_preload_list(s->sprites, 5);
    sfx_prepare_list(s->sfx, 4);
    entity_set_sprite_set(o, s->sprites[0]);
    s->ent = o;
    o->mass = s->mass;
    o->flags = s->side & 3 | 0x10C;
    o->wait = 0;
    o->f24 = s->turn_rate;
    o->wait2 = 0;
    o->life = 1;
    o->facing = melee_rand(1) % 16 << 4;
    do {
        o->old.x = melee_rand(1) % 10000 << 16;
        o->old.y = melee_rand(1) % 10000 << 16;
        o->pos = o->old;
    } while (sub_050550(o) || sub_050700(o));
    o->update = ship_update_movement;
    o->commit = ship_update_weapons;
    o->on_death = ship_start_explosion;
    o->hit = ship_on_hit;
    vec_zero(&o->vel);
    o->f43 = 0;
    o->owner = s;
    if (interface_is_running()) {
        r = melee_rosters[player][melee_device[player]];
        o->owner->f1c = r[3];
        o->owner->crew = r[1];
        if (o->owner->crew > o->owner->max_crew)
            o->owner->max_crew = o->owner->crew;
    } else {
        o->owner->f1c = s->f1c;
    }
    if (o->owner->f1c)
        s->init(o);
    if (melee_device[0] >= 0 && melee_device[1] >= 0) {
        melee_redraw_scene();
    } else if (melee_state == 2) {
        clear_screen(0);
        melee_redraw_scene();
    }
    return o;
}

void melee_starfield_init(void)
{
    int i;

    star_sprite = sprite_init();
    load_sprite_sequence(&star_sprite, 0x10000, 9, 1);
    sub_061740(2);
    for (i = 0; i < 60; i++) {
        star_x[i] = sub_06171c() % 10000;
        star_y[i] = sub_06171c() % 10000;
    }
}

void melee_starfield_free(void)
{
    sprite_free(&star_sprite);
}
