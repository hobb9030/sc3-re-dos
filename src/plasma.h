/* The planet surface (plasma map), SC3.EXE 0x1E690-0x1EF7F: declarations shared by plasma.c,
   plasma2.c, plasma3.c and wip/plaswip.c. */
#ifndef PLASMA_H
#define PLASMA_H

#pragma pack(1)
struct planet {
    char pad[0x10];
    int temp_min;                   /* +0x10 */
    int temp_max;                   /* +0x14 */
};
struct point {
    short x, y;
};
#pragma pack()

#define MAP(x, y) plasma_map[(x) + y * 0x280]

extern unsigned char *plasma_map;
extern int plasma_step, plasma_levels, plasma_depth;
extern signed char plasma_scale;
extern int plasma_rough;
extern int plasma_temp_min, plasma_temp_max;
extern short orbit_planet;
extern unsigned char palette_lut[768];

void *malloc(int size);
int free(void *p);
void *memset(void *p, int c, unsigned n);
void *memcpy(void *d, void *s, unsigned n);
#pragma intrinsic(memcpy)
struct planet *planet_get(short n);
char planet_is_visited(short n);
int read_picture_header(int id);
int planet_get_min_y(void);
int planet_get_max_z(void);
int sub_06171c(void);
char *get_pixel_addr(short x, short y);

void plasma_map_alloc(void);
void plasma_map_free(void);
void plasma_map_build_palette(void);
int plasma_map_sample(struct point pt);
void plasma_map_generate(int x1, int y1, int x2, int y2);
void plasma_map_init(void);

#endif
