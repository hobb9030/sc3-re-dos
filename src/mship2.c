/* Ships in battle, SC3.EXE 0x46C20-0x471EF: ship_ion_trail, ship_warp_update, ship_update_movement,
   ship_update_weapons. */
#include "mship.h"
#include "sprite.h"

extern struct sprite star_sprite;
int coord_wrap_x(int x);
int coord_wrap_y(int y);
extern char dat_0a98ac[], dat_0a98c4[], dat_0a98b8[];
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
void ship_ion_trail(struct mobj *o);

void ship_ion_trail(struct mobj *o)
{
    struct mobj *t;
    unsigned char a, c;
    unsigned short u;
    short off;

    if (o->flags & 4) {
        t = melee_object_new(dat_0a98ac);
        a = o->facing;
        off = entity_sprite_bottom_offset(o);
        melee_object_insert_before(t, melee_object_first());
        t->wait2 = 1;
        t->life = t->wait2 & 0xFF;
        t->flags = 0x448;
        entity_set_class(t, 1);
        entity_set_color(t, 0x12);
        t->old = o->old;
        a += 0x80;
        t->old.x += fixmul(off << 16, fcos(a));
        t->old.y += fixmul(off << 16, fsin(a));
        t->on_death = ship_ion_trail;
        t->owner = o->owner;
        t->pos = t->old;
        t->life--;
        t->flags |= 0x800;
        return;
    }
    c = entity_get_color(o);
    if (c < 0x1E) {
        o->life = o->wait2;
        entity_set_color(o, c + 1);
        o->flags &= ~0x30;
        o->flags |= 0x20;
    }
}

void ship_warp_update(struct mobj *o)
{
    struct mobj *t, *w;
    unsigned char a;
    unsigned short u;
    int k;

    if (o->flags & 4) {
        if (o->flags & 8) {
            o->life = 15;
            o->update = ship_warp_update;
            o->commit = 0;
            entity_set_class(o, 0);
            o->flags |= 0x460;
        } else if (o->life < 15) {
            if (o->life == 1 && o->owner->crew) {
                entity_set_class(o, 4);
                vec_zero(&o->vel);
                o->update = ship_update_movement;
                o->flags &= ~0x460;
                o->commit = ship_update_weapons;
                o->flags |= 0x20;
            }
            return;
        }
    }
    if (!(o->owner->ent->flags & 0x40)) {
        o->update = 0;
        return;
    }
    w = t = melee_object_new(dat_0a98b8);
    melee_object_append(t);
    a = o->facing;
    t->wait2 = 1;
    t->life = t->wait2 & 0xFF;
    t->flags = 0x448;
    entity_set_class(t, 3);
    entity_set_color(t, 0x12);
    entity_set_sprite_set(t, o->owner->sprites[0]);
    t->old = o->old;
    t->facing = o->facing;
    if (!(o->flags & 4)) {
        t->old.x += fixmul(0x15E0000, fcos(a));
        t->old.y += fixmul(0x15E0000, fsin(a));
        o->update = 0;
    } else if (o->owner->crew) {
        t->old.x -= fixmul(fixmul(0x15E0000, fcos(a)), o->life - 1 << 16);
        t->old.y -= fixmul(fixmul(0x15E0000, fsin(a)), o->life - 1 << 16);
        t->old.x = coord_wrap_x(t->old.x);
        t->old.y = coord_wrap_y(t->old.y);
    }
    w->update = ship_warp_update;
    w->on_death = ship_ion_trail;
    w->owner = o->owner;
}

void ship_update_movement(struct mobj *o)
{
    struct mship *s;
    void *w;
    unsigned short r;

    s = o->owner;
    s->flags &= ~0x1F;
    if (o->flags & 8) {
        if (s->pre)
            s->pre(o);
        w = o->f43;
        if (w != 0)
            goto other;
        play_sfx(0xF20, 1, w);
        ship_warp_update(o);
        return;
    other:
        o->f43 = 0;
        if (melee_get_other_ship(o))
            melee_play_battle_music();
        return;
    }
    SHIP_STATE(s) |= s->keys & 0x1F;
    if (s->regen_wait > 0)
        s->regen_wait--;
    else if (s->energy < s->max_energy || s->regen < 0)
        ship_add_energy(s, s->regen);
    if (s->pre)
        s->pre(o);
    if (o->wait > 0) {
        o->wait--;
    } else if (s->keys & 3) {
        if (s->keys & 1)
            o->facing -= s->turn_rate;
        else
            o->facing += s->turn_rate;
        o->flags |= 0x20;
        o->wait = s->turn_reload;
    }
    if (o->wait2 > 0) {
        o->wait2--;
        return;
    }
    if (s->keys & 4) {
        r = ship_apply_thrust(o);
        SHIP_STATE(s) &= ~0x1C0;
        SHIP_STATE(s) |= r;
        o->wait2 = s->thrust_reload;
        if (entity_get_class(o) != (char)3 || entity_get_color(o))
            ship_ion_trail(o);
    }
}

void ship_update_weapons(struct mobj *o)
{
    struct mship *s;
    struct mobj *out[6];
    int n, i;

    s = o->owner;
    if (s->crew == 0)
        return;
    if (s->weapon_wait > 0) {
        s->weapon_wait--;
    } else if (s->keys & 8 && ship_add_energy(s, -s->weapon_cost)) {
        n = s->weapon(o, out);
        if (n) {
            for (i = 0; i < n; i++) {
                if (out[i]) {
                    out[i]->owner = s;
                    melee_object_append(out[i]);
                }
            }
            play_sfx(s->sfx[0], 1, 0);
        }
        s->weapon_wait = s->weapon_reload;
    }
    if (s->special_wait > 0)
        s->special_wait--;
    if (s->special)
        s->special(o);
}
