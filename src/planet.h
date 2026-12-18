/* Planets, SC3.EXE 0x2B530-0x2B9A6: the table of 1028 planets and moons (system, flags,
   position, environment), names like "Sol 3b", owners, saving. */
#ifndef PLANET_H
#define PLANET_H

#include <stdio.h>

#pragma pack(1)
struct planet {                     /* 0x2C bytes */
    short system;                   /* +0x00 */
    union {                         /* +0x02 */
        unsigned short w;
        struct {
            unsigned char b0 : 1;
            unsigned char explored : 1;
            unsigned char b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1;
            unsigned char moon : 1;
        } b;
    } flags;
    char pad4[8];
    int x, y, z;                    /* +0x0C */
    unsigned char env[4];           /* +0x18 */
    char pad1c[0x10];
};

struct planet_remap_entry {
    short from, to;
};

struct planet_colony {
    char pad[8];
    signed char race;               /* +0x08 */
    signed char side;               /* +0x09 */
    char pada[6];
    short pop;                      /* +0x10 */
};

struct err8 {
    char s[8];
};
#pragma pack()

extern struct planet planet_table[1028];
extern int planet_max_x, planet_min_y, planet_max_z;
extern struct planet_remap_entry planet_remap[7];
extern char planet_name_buf[];
extern char dat_0a8914[];           /* "%s %d%c" */
extern struct err8 dat_0a891c;      /* "<ERROR>" */

void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);
void digsite_reset_planet(short planet);
char **system_get(int system);
void system_mark_visited(int system);
int  system_get_planet_count(short system);
int  system_get_first_planet(short system);
void colony_clear(short planet);
struct planet_colony *colony_find(short n);

void planet_compute_bounds(void);
int planet_get_min_y(void);
int planet_get_max_z(void);
struct planet *planet_get(short n);
char planet_test_flag(short n, unsigned short flag);
void planet_set_flag(short n, unsigned short flag, char on);
void planet_mark_explored(short n);
int planet_get_system(short n);
short planet_prev_visible(short n);
int planet_ordinal_in_system(short n);
int planet_index_in_system(short n);
char planet_same_system(short a, short b);
char *planet_format_name(short n);
int planet_get_x(short n);
short planet_remap_id(short id);
char planet_is_visited(short n);
signed char planet_richest_owner(short sys);
signed char planet_richest_side(short sys);
void planet_reset_visit(short n);
void save_chunk_plan(void);
void load_chunk_plan(void);

#endif
