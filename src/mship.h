/* Battle objects and the ships of HyperMelee (shared by the mship*.c files). */
#pragma pack(1)
struct mobj;

struct hitpt {
    int x, y;
};

struct mpos {
    int x, y;
};

struct mship {                      /* a ship in battle, 0x5A bytes (templates: melee_ship_defs) */
    unsigned short cls;
    char *name;                     /* +0x02: object name for melee_object_new */
    char pad6[0x0C];
    struct mobj *ent;               /* +0x12 */
    signed char keys;               /* +0x16: 8 fire */
    unsigned char flags;            /* +0x17 */
    unsigned char flags2;           /* +0x18 */
    signed char weapon_wait;        /* +0x19 */
    signed char special_wait;       /* +0x1A */
    signed char regen_wait;         /* +0x1B */
    unsigned char f1c;              /* +0x1C */
    unsigned char f1d;              /* +0x1D */
    unsigned char f1e;              /* +0x1E */
    signed char regen;              /* +0x1F: energy per regeneration */
    signed char weapon_cost;        /* +0x20 */
    char pad21;
    signed char regen_reload;       /* +0x22 */
    unsigned char turn_reload;      /* +0x23 */
    unsigned char turn_rate;        /* +0x24 */
    unsigned char thrust_reload;    /* +0x25 */
    signed char weapon_reload;      /* +0x26 */
    signed char special_reload;     /* +0x27 */
    unsigned char mass;             /* +0x28 */
    unsigned short side;            /* +0x29 */
    signed char crew;               /* +0x2B */
    signed char max_crew;           /* +0x2C */
    signed char energy;             /* +0x2D */
    signed char max_energy;         /* +0x2E */
    void (*pre)(struct mobj *o);                            /* +0x2F */
    void (*special)(struct mobj *o);                        /* +0x33 */
    unsigned char (*weapon)(struct mobj *o, struct mobj **out); /* +0x37 */
    void (*init)(struct mobj *o);                           /* +0x3B */
    void *input;                    /* +0x3F */
    char pad43[4];
    short f47;                      /* +0x47 */
    short f49;                      /* +0x49 */
    unsigned char sprites[5];       /* +0x4B */
    short sfx[4];                   /* +0x50: [0] the weapon */
    short death_sfx;                /* +0x58 */
};

struct mvec {                       /* angle and a 16.16 vector */
    unsigned char angle;
    int x, y;
};

struct mobj {
    char *name;
    struct mobj *prev;                                      /* +0x04 */
    struct mobj *next;                                      /* +0x08 */
    void (*update)(struct mobj *o);                         /* +0x0C */
    void (*commit)(struct mobj *o);                         /* +0x10 */
    void (*hit)(struct mobj *o, struct mobj *by, struct hitpt at); /* +0x14 */
    void (*on_death)(struct mobj *o);                       /* +0x18 */
    unsigned short flags;                                   /* +0x1C */
    unsigned char facing;                                   /* +0x1E */
    unsigned char hp;                                       /* +0x1F */
    unsigned short life;                                    /* +0x20 */
    unsigned char mass;                                     /* +0x22 */
    unsigned char wait;                                     /* +0x23: animation or turn */
    unsigned char f24;                                      /* +0x24 */
    unsigned char wait2;                                    /* +0x25: animation reload or thrust */
    struct mvec vel;                                        /* +0x26 */
    struct mpos old;                                        /* +0x2F */
    struct mpos pos;                                        /* +0x37 */
    struct mship *owner;                                    /* +0x3F */
    void *f43;                                              /* +0x43 */
    unsigned char f47;                                      /* +0x47 */
    short f48;                                              /* +0x48: a size (class 2: 0x2BDC1 in 16.16, scaled) */
    unsigned char color;                                    /* +0x4A */
    unsigned char f4b;                                      /* +0x4B */
    void *f4c;                                              /* +0x4C: sprite set; +5 the frame count */
    unsigned char frame;                                    /* +0x50 */
};

struct laser {                      /* a laser shot for weapon_spawn_laser, 0x16 bytes */
    int x, y;
    int dx, dy;
    unsigned short flags;           /* +0x10 */
    short life;                     /* +0x12 */
    unsigned char facing;           /* +0x14 */
    unsigned char color;            /* +0x15 */
};

struct missile {                    /* a missile for weapon_spawn_missile, 0x1D bytes */
    int x, y;
    unsigned short flags;           /* +0x08 */
    short dist;                     /* +0x0A: from the ship */
    short speed;                    /* +0x0C */
    short hp;                       /* +0x0E */
    short mass;                     /* +0x10 */
    unsigned char facing;           /* +0x12 */
    unsigned short life;            /* +0x13 */
    void (*update)(struct mobj *o); /* +0x15 */
    short wait2;                    /* +0x19 */
    unsigned char sprite;           /* +0x1B */
    unsigned char f47;              /* +0x1C */
};

struct aitgt {                      /* an object the AI watches, 8 bytes */
    struct mobj *obj;
    unsigned char f4;               /* +0x04: an angle offset (sub_048320) */
    unsigned short dist;            /* +0x05 */
    unsigned char mode;             /* +0x07 */
};

struct ai {                         /* what a computer-controlled ship sees (sub_048c00 walks it as
                                       an array of struct aitgt) */
    struct aitgt ship;              /* the enemy ship */
    struct aitgt other;             /* +0x08 */
    struct aitgt threat;            /* +0x10: the nearest weapon */
};
#pragma pack()

struct mobj *weapon_spawn_laser(struct laser *l);
struct mobj *weapon_spawn_missile(struct missile *m);

/* the 16-bit state of a ship at +0x17: low 5 bits the keys of the frame, 0xC0 the thrust */
#define SHIP_STATE(s) (*(unsigned short *)&(s)->flags)

extern int sin_table[256];

int fixmul(int a, int b);
#pragma aux fixmul = "imul edx" "shrd eax,edx,16" "adc eax,0" parm [eax] [edx] value [eax] modify [edx];
/* sine and cosine of an angle 0..255 (16.16): inline code of the original, argument in bx */
int fsin(unsigned short a);
#pragma aux fsin = "and ebx,0FFh" "mov eax,sin_table[ebx*4]" parm [bx] value [eax] modify [ebx];
int fcos(unsigned short a);
#pragma aux fcos = "add bx,40h" "and ebx,0FFh" "mov eax,sin_table[ebx*4]" parm [bx] value [eax] modify [ebx];

struct mobj *melee_object_first(void);
struct mobj *melee_object_new(char *name);
void entity_set_class(struct mobj *o, unsigned char c);
void entity_set_color(struct mobj *o, unsigned char c);
int entity_sprite_bottom_offset(struct mobj *o);
void vec_set_xy(struct mvec *v, int x, int y);
short melee_rand(char a);
void melee_draw_player_crew_bar(unsigned short player);
void melee_object_append(struct mobj *o);
void play_sfx(short n, int loops, void *eos);
void music_stop(short n);
void entity_next_frame(struct mobj *o);
void vec_zero(struct mvec *v);
char ship_add_energy(struct mship *s, signed char e);
char ship_add_crew(struct mship *s, signed char c);
void entity_take_damage(struct mobj *o, signed char dmg);
struct mobj *melee_get_other_ship(struct mobj *s);
void ship_spawn_explosion(struct mobj *o);
void ship_death_sequence(struct mobj *o);
void ship_warp_update(struct mobj *o);
void ship_ion_trail(struct mobj *o);
unsigned short ship_apply_thrust(struct mobj *o);
void melee_play_battle_music(void);
char entity_get_class(struct mobj *o);
char entity_get_color(struct mobj *o);
