/* Battle sprites and the radar, SC3.EXE 0x3DFA0-0x3E7DF: declarations shared by sprset*.c and
   wip/sprsewip.c. */
#ifndef SPRSET_H
#define SPRSET_H

#include <stdlib.h>

#pragma pack(1)
struct sprite {
    char pad[0x1E];
};
struct sprite_set {                 /* 0x17 bytes */
    char *name;
    unsigned char frames;           /* +0x04: frames per set */
    unsigned char count;            /* +0x05: sets */
    unsigned pic1;                  /* +0x06 */
    unsigned pic2;                  /* +0x0A */
    struct sprite *sets1;           /* +0x0E */
    struct sprite *sets2;           /* +0x12 */
    char used;                      /* +0x16 */
};
struct mobj {
    char pad0[8];
    struct mobj *next;              /* +0x08 */
    char padc[0x33];
    unsigned char *ship;            /* +0x3F */
    char pad43[9];
    struct sprite_set *set;         /* +0x4C */
};
#pragma pack()

extern struct sprite_set dat_0c1994[0x5D];
extern char dat_0c1978;             /* the radar is drawn */
extern short dat_0c1988, dat_0c198a;    /* the centre of the radar */
extern short dat_0c198c;            /* its range */
extern unsigned short dat_0c1210;   /* the scale of the battle */
extern char dat_0c1200, dat_0c1201;
extern int dat_0c21f8;              /* the memory owner of the frame arrays */
extern char dat_0a969c[];           /* "SC3 FRAME ARRAY" */

short melee_rand(char a);
void melee_rescale_sprite_set(char set, unsigned short scale);
int set_color(short c);
int draw_line(short x1, short y1, short x2, short y2);
int fill_rect_engine(short x1, short y1, short x2, short y2, short flags);
void sprite_array_free(struct sprite *a, int n);


int mem_add_owner(int (*fn)(void *p), char *name);
void ptr_set_owner(void *p, int owner);
struct sprite sprite_init(void);
int load_sprite_sequence(struct sprite *s, unsigned id, int count, int repeat);
struct mobj *melee_object_first(void);

int melee_world_to_screen_x(int x);
int melee_world_to_screen_y(int y);
void sprite_set_free_frames(struct sprite_set *s);
void sprite_set_load_frames(struct sprite_set *s);

void melee_battle_background_setup(void);
int melee_world_to_screen_x(int x);
int melee_world_to_screen_y(int y);
void melee_draw_world_rect(int x1, int y1, int x2, int y2, int color);
void melee_draw_world_line(int x1, int y1, int x2, int y2, int color);
void sprite_set_free_frames(struct sprite_set *s);
void sprite_set_load_frames(struct sprite_set *s);
void sprite_sets_gc(void);
void sprite_sets_free_all(void);
void sprite_sets_preload_list(unsigned char *list, int n);

#endif
