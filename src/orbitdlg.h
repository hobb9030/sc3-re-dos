/* The orbit view, SC3.EXE 0x19200-0x1E690: declarations shared by the transfer dialogs
   (orbit3.c ...). */
#ifndef ORBITDLG_H
#define ORBITDLG_H

#pragma pack(1)
struct point {
    short x, y;
};
struct w2rec {                      /* widget2 record, 0x1E bytes */
    int x1, y1, x2, y2;
    unsigned short flags;           /* +0x10: 1 hidden */
    char *tip;                      /* +0x12 */
    unsigned pic;                   /* +0x16 */
    void *sprite;                   /* +0x1A */
};
struct w3rec {                      /* widget3 record (slider), 0x26 bytes */
    int x1, y1, x2, y2;
    int f10;
    int min;                        /* +0x14 */
    int value;                      /* +0x18 */
    int max;                        /* +0x1C */
    unsigned short flags;           /* +0x20 */
    char *label;                    /* +0x22 */
};
struct w5rec {                      /* widget5 record (number), 0x22 bytes */
    int x1, y1, x2, y2;
    void *value;                    /* +0x10 */
    unsigned short flags;           /* +0x14 */
    char pad16[0xC];
};
struct gui_group {                  /* 0x4C bytes */
    int x, y;
    int w;                          /* +0x08 */
    int h;                          /* +0x0C */
    char pad10[0x1A];
    char *title;                    /* +0x2A */
    char pad2e[0x1E];
};
struct object {
    short owner;                    /* +0x00: -1 = the player's */
    unsigned pic;                   /* +0x02 */
    short kind;                     /* +0x06 */
    short f8;
    int count;                      /* +0x0A */
    char *tip;                      /* +0x0E */
};
struct colony {
    short planet;
    short x, y;                     /* +0x02 */
    unsigned short flags;
    signed char side;               /* +0x08 */
    signed char race;               /* +0x09 */
    signed char ship_race;
    signed char eff;
    int growth;
    short pop;                      /* +0x10 */
    int raw;                        /* +0x12 */
    int material;                   /* +0x16 */
    int ru;                         /* +0x1A */
    signed char stored_object;
    signed char building;
    unsigned char prio[12];
    unsigned char level[12];
    unsigned char rate[4];          /* +0x38 */
};
struct digsite {
    short planet;
    short x, y;                     /* +0x02 */
    char pad6[5];
    unsigned short flags;           /* +0x0B */
    char padd[5];
    signed char race;               /* +0x12 */
    char pad13;
    short crew;                     /* +0x14 */
};
#pragma pack()

extern short orbit_planet;
extern short orbit_selected;
extern int orbit_dialog;
extern char *orbit_dig_tip, *orbit_colony_tip;

struct object *object_get(signed char o);
signed char object_of_kind(signed char k);
struct colony *colony_find(short planet);
int colony_apply_rate0(short planet);
int colony_apply_rate7(short planet);
short digsite_find_by_planet(short planet);
struct digsite *digsite_get(short n);
char digsite_test_flag(short n, unsigned short flag);
int digsite_rate_max(void);
unsigned race_colony_icon(signed char race);
unsigned race_digsite_icon(signed char race);
void gui_group_push(void *g, struct point p);
void gui_draw_all(void);
void widget1_add_n(void *w, int n);
void widget2_add_n(void *w, int n);
void widget3_add_n(void *w, int n);
void widget5_add_n(void *w, int n);
void widget2_set_flags(int n, unsigned short f, char on);

#endif
