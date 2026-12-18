/* Ships in battle, drafts: ship_on_hit (0x471F0, matches since 24.11: the flags of `by` read
   into an `unsigned short f` local first - `f = by->flags; if (!(f & 0x400))` - which moved
   the constants 1/0 of play_sfx to ecx/esi), ship_spawn_explosion (0x472A0, the register of the
   loop counter: cl in the original, ch here).
   Tried (rewrite round, 24.11), ship_spawn_explosion: locals for the switch value, every
   melee_rand result and d << 16; `d = d + 0x20`, `<= 0x54`, operand order of the old.x sums,
   `d * 0x10000`, e/w swapped in the uses; all 360 declaration orders with n/d as char or
   signed char; permute.py 8 rounds (score 83 unchanged).
   Tried without effect (23.11): ship_on_hit - if/else or a local instead of the ?: (worse), the
   test of dmg in 12 forms, casts; permute.py --equiv 0 (struct argument) only traded the
   constants for the test of dmg. ship_spawn_explosion - all declaration orders, the counter
   type and the form of `--n`, own variables for the second angle/distance.
   Tried (near round, 24.11), ship_spawn_explosion: unused labels (block boundaries) at the end of
   the loop body, before the second angle and before `w->update`; `n--; } while (n)` - no gain. */
#include "../mship.h"
#include "../sprite.h"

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
void entity_take_damage(struct mobj *o, signed char dmg);

void ship_spawn_explosion(struct mobj *o)
{
    unsigned char a;
    signed char n;
    signed char d;
    struct mobj *e, *w;

    switch ((unsigned char)(0x24 - o->life)) {
    case 0:
    case 1:
    case 2:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
        n = 1;
        break;
    case 25:
        o->update = 0;
        n = 1;
        break;
    case 3:
    case 4:
    case 5:
    case 18:
    case 19:
        n = 2;
        break;
    case 15:
        entity_set_class(o, 0);
        o->flags |= 0x20;
        /* fall through */
    default:
        n = 3;
    }
    do {
        w = e = melee_object_new(dat_0a98c4);
        melee_object_append(e);
        e->flags = 0x448;
        e->life = 9;
        entity_set_class(e, 4);
        entity_set_sprite_set(e, explosion_sprites[(unsigned)melee_rand(1) % 5]);
        a = melee_rand(1);
        d = melee_rand(1) % 8 * 10;
        if ((unsigned char)melee_rand(1) < 0x55)
            d += 0x20;
        w->old.x = o->old.x + fixmul(d << 16, fcos(a));
        w->old.y = o->old.y + fixmul(d << 16, fsin(a));
        w->update = entity_play_animation;
        a = melee_rand(1);
        d = melee_rand(1) % 5 * 10;
        vec_set_xy(&w->vel, fixmul(d << 16, fcos(a)), fixmul(d << 16, fsin(a)));
    } while (--n);
}
