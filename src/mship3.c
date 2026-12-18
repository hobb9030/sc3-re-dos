/* Ships in battle, SC3.EXE 0x47270-0x4729F: entity_play_animation. */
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

void entity_play_animation(struct mobj *o)
{
    if (o->wait > 0) {
        o->wait--;
        return;
    }
    entity_next_frame(o);
    o->wait = o->wait2;
    o->flags |= 0x20;
}
