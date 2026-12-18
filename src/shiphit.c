/* Ships in battle, SC3.EXE 0x471F0-0x4726F: ship_on_hit. The flags of `by` are read into an
   unsigned short local first - that moves the constants of play_sfx to ecx/esi. */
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
void entity_take_damage(struct mobj *o, signed char dmg);

void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at)
{
    unsigned char dmg;
    unsigned short f;

    f = by->flags;
    if (!(f & 0x400)) {
        o->flags |= 0x80;
        if (by->mass > 100) {
            dmg = o->hp >> 2;
            if (!dmg)
                dmg = 1;
            entity_take_damage(o, dmg);
            play_sfx(dmg / 2 + 0xE76 < 0xE79 ? dmg / 2 + 0xE76 : 0xE79, 1, 0);
        }
    }
}
