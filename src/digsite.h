/* Dig sites, SC3.EXE 0x27FE0-0x283D3: digsite.c, digreset.c, digsave.c and the drafts in
   wip/digwip.c. 28 sites on planets; once begun, the dig advances with time and gives an
   object and an amount of a resource. */
#ifndef DIGSITE_H
#define DIGSITE_H

#pragma pack(1)
struct digsite {                    /* 0x16 bytes */
    short planet;                   /* +0x00 */
    char pad2[4];
    signed char object;             /* +0x06: -1 = taken */
    int needed;                     /* +0x07 */
    union {                         /* +0x0B */
        unsigned short w;
        struct dig_bits {
            unsigned char collected : 1;
            unsigned char begun : 1;
            unsigned char done : 1;
        } b;
    } flags;
    int progress;                   /* +0x0D */
    unsigned char rate;             /* +0x11 */
    signed char kind;               /* +0x12 */
    char f13;
    short amount;                   /* +0x14 */
};

struct digsite_save {               /* 12 bytes */
    signed char object;
    int progress;
    unsigned char rate;
    unsigned short flags;
    signed char kind;
    char f13;
    short amount;
};

struct object_rec {
    char pad[10];
    unsigned amount;                /* +0x0A */
};
#pragma pack()

extern struct digsite digsite_table[28];
extern int digsite_ticks;
extern short orbit_planet;

int  get_ticks(void);
void ui_post_event(int type, int arg);
void planet_set_flag(int planet, int flag, int on);
void object_consume(int object);
struct object_rec *object_get(int object);
signed char object_of_kind(signed char kind);
void play_sfx(short n, int loops, void *eos);
void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);

void digsite_collect(void);

struct digsite *digsite_get(short n);
int digsite_capacity(void);
int digsite_find_by_planet(short planet);
int digsite_rate_max(void);
char digsite_test_flag(short n, unsigned short flag);
void digsite_set_flag(short n, unsigned short flag, char on);
void digsite_special_reset(void);
void digsite_collect(void);
void digsite_reset_planet(short planet);
void save_chunk_digs(void);
void load_chunk_digs(void);
void digsite_begin(short n);
void digsite_advance(void);

#endif
