/* Objects (artifacts and resources), SC3.EXE 0x292A0-0x29C2B: the table of 123 objects
   (where, value, flags, amount), mappings and handlers per resource kind, the resource
   pool, research points, resource units, saving. */

#pragma pack(1)
struct object {                     /* 0x22 bytes */
    short where;                    /* +0x00: planet, -1 absent, -2 used */
    int value;                      /* +0x02 */
    char pad6[2];
    unsigned short flags;           /* +0x08 */
    unsigned amount;                /* +0x0A */
    char pade[0x14];
};

struct object_save {                /* 8 bytes */
    short where;
    unsigned short flags;
    unsigned amount;
};
#pragma pack()

extern struct object object_table[123];
extern int resource_pool, research_points, ru_amount;

void ui_post_event(int type, int arg);
char sub_04a3d0(unsigned char arg);
char sub_04afe0(unsigned char arg);
char sub_04b8e0(unsigned char arg);
char sub_04bd00(unsigned char arg);
char sub_04c790(unsigned char arg);
char sub_04cab0(unsigned char arg);
char sub_04d750(unsigned char arg);
char sub_04dbb0(unsigned char arg);
char sub_04e740(unsigned char arg);
char sub_04ea50(unsigned char arg);
char sub_04ee70(unsigned char arg);
char sub_04f5c0(unsigned char arg);
char sub_04fd40(unsigned char arg);
char sub_050100(unsigned char arg);
char sub_050530(unsigned char arg);
char sub_051be0(unsigned char arg);
char sub_052510(unsigned char arg);
char sub_052c60(unsigned char arg);
char sub_0531f0(unsigned char arg);
char sub_053630(unsigned char arg);
char sub_053970(unsigned char arg);
char sub_053de0(unsigned char arg);
char sub_054770(unsigned char arg);
char sub_054c60(unsigned char arg);
char sub_055110(unsigned char arg);
char sub_055760(unsigned char arg);
char sub_055d60(unsigned char arg);
int sub_04a410(void);
int sub_04aff0(void);
int sub_04b8f0(void);
int sub_04c7a0(void);
int sub_04cac0(void);
int sub_04d790(void);
int sub_04dbc0(void);
int sub_04e750(void);
int sub_04ea60(void);
int sub_04ee80(void);
int sub_04f5d0(void);
int sub_04fd50(void);
int sub_050110(void);
int sub_050540(void);
int sub_051c20(void);
int sub_052550(void);
int sub_052ca0(void);
int sub_053230(void);
int sub_053640(void);
int sub_053980(void);
int sub_053df0(void);
int sub_054780(void);
int sub_054c70(void);
int sub_055120(void);
int sub_055770(void);
int sub_055d70(void);
void play_sfx(short n, int loops, void *eos);
char colony_can_host_object(short planet);
void colony_store_object(short planet, signed char o);
void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);
char object_test_flag(signed char o, unsigned short flag);
char object_is_absent(signed char o);
void object_mark_used(signed char o);
int  object_value(signed char o);
signed char object_kind_of_res(signed char k);
signed char object_of_kind(signed char k);

struct object *object_get(signed char o)
{
    if (o >= 0 && o < (signed char)123)
        return &object_table[o];
    return 0;
}

int object_capacity(void)
{
    return 123;
}

void object_set_flag(signed char o, unsigned short flag, char on)
{
    struct object *p;

    p = object_get(o);
    if (p) {
        if (on)
            p->flags |= flag;
        else
            p->flags &= ~flag;
    }
}

char object_test_flag(signed char o, unsigned short flag)
{
    struct object *p;

    p = object_get(o);
    if (p)
        return (p->flags & flag) == flag;
    return 0;
}

void object_set_value(signed char o, int v)
{
    struct object *p;

    p = object_get(o);
    if (p)
        p->value = v;
}

signed char object_kind_of_res(signed char k)
{
    switch ((unsigned char)k) {
    case 0:
        return 27;
    case 1:
        return 28;
    case 2:
        return 29;
    case 3:
        return 30;
    case 4:
        return 31;
    case 5:
        return 32;
    case 6:
        return 33;
    case 7:
        return 34;
    case 8:
        return 35;
    case 9:
        return 36;
    case 10:
        return 37;
    case 12:
        return 38;
    case 13:
        return 39;
    case 14:
        return 40;
    case 15:
        return 41;
    case 17:
        return 42;
    case 18:
        return 43;
    case 19:
        return 44;
    case 20: case 21:
        return 45;
    case 22:
        return 47;
    case 23:
        return 48;
    case 24:
        return 49;
    case 25:
        return 50;
    case 26:
        return 51;
    case 27:
        return 52;
    case 28:
        return 53;
    case 11: case 16: default:
        return -1;
    }
}

signed char res_of_object(signed char k)
{
    switch ((unsigned char)k) {
    case 0: case 27:
        return 0;
    case 1: case 28:
        return 1;
    case 2: case 29:
        return 2;
    case 9: case 30: case 37:
        return 10;
    case 3: case 31:
        return 4;
    case 4: case 32:
        return 5;
    case 5: case 33:
        return 6;
    case 6: case 34:
        return 7;
    case 7: case 35:
        return 8;
    case 8: case 36:
        return 9;
    case 10: case 38:
        return 12;
    case 11: case 39:
        return 13;
    case 12: case 40:
        return 14;
    case 13: case 41:
        return 15;
    case 14:
        return 16;
    case 15: case 42:
        return 17;
    case 16: case 43:
        return 18;
    case 17: case 44:
        return 19;
    case 18: case 45:
        return 20;
    case 46:
        return 21;
    case 20: case 47:
        return 22;
    case 21: case 48:
        return 23;
    case 22: case 49:
        return 24;
    case 23: case 50:
        return 25;
    case 24: case 51:
        return 26;
    case 25: case 52:
        return 27;
    case 26: case 53:
        return 28;
    case 19: default:
        return -1;
    }
}

signed char object_of_kind(signed char k)
{
    switch ((unsigned char)k) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3: case 10:
        return 9;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    case 7:
        return 6;
    case 8:
        return 7;
    case 9:
        return 8;
    case 12:
        return 10;
    case 13:
        return 11;
    case 14:
        return 12;
    case 15:
        return 13;
    case 17:
        return 15;
    case 18:
        return 16;
    case 19:
        return 17;
    case 20:
        return 18;
    case 22:
        return 20;
    case 23:
        return 21;
    case 24:
        return 22;
    case 25:
        return 23;
    case 26:
        return 24;
    case 27:
        return 25;
    case 28:
        return 26;
    case 11: case 16: case 21: default:
        return -1;
    }
}

char res_object_available(unsigned char k)
{
    signed char o;

    o = -1;
    switch (k) {
    case 1:
        o = 102;
        break;
    case 2:
        o = 103;
        break;
    case 5:
        o = 104;
        break;
    case 6:
        o = 105;
        break;
    case 7:
        o = 106;
        break;
    case 8:
        o = 107;
        break;
    case 9:
        o = 108;
        break;
    case 10:
        o = 109;
        break;
    case 12:
        o = 110;
        break;
    case 14:
        o = 111;
        break;
    case 15:
        o = 112;
        break;
    case 17:
        o = 113;
        break;
    case 18:
        o = 114;
        break;
    case 19:
        o = 115;
        break;
    case 22:
        o = 116;
        break;
    case 23:
        o = 117;
        break;
    case 24:
        o = 118;
        break;
    case 25:
        o = 119;
        break;
    case 26:
        o = 120;
        break;
    case 27:
        o = 121;
        break;
    case 28:
        o = 122;
        break;
    case 0: case 3: case 4: case 11: case 13: case 16: case 20: case 21:
        break;
    }
    if (o != (signed char)-1)
        return object_is_absent(o) && object_test_flag(o, 0x20);
    return 0;
}

char res_dispatch(unsigned char k, unsigned char arg)
{
    switch (k) {
    case 0:
        return sub_04a3d0(arg);
    case 1:
        return sub_04afe0(arg);
    case 2:
        return sub_04b8e0(arg);
    case 3:
        return sub_04bd00(arg);
    case 4:
        return sub_04c790(arg);
    case 5:
        return sub_04cab0(arg);
    case 6:
        return sub_04d750(arg);
    case 7:
        return sub_04dbb0(arg);
    case 8:
        return sub_04e740(arg);
    case 9:
        return sub_04ea50(arg);
    case 10:
        return sub_04ee70(arg);
    case 12:
        return sub_04f5c0(arg);
    case 13:
        return sub_04fd40(arg);
    case 14:
        return sub_050100(arg);
    case 15:
        return sub_050530(arg);
    case 17:
        return sub_051be0(arg);
    case 18:
        return sub_052510(arg);
    case 19:
        return sub_052c60(arg);
    case 20:
        return sub_0531f0(arg);
    case 21:
        return sub_053630(arg);
    case 22:
        return sub_053970(arg);
    case 23:
        return sub_053de0(arg);
    case 24:
        return sub_054770(arg);
    case 25:
        return sub_054c60(arg);
    case 26:
        return sub_055110(arg);
    case 27:
        return sub_055760(arg);
    case 28:
        return sub_055d60(arg);
    }
    return 0;
}

int res_handler(unsigned char k)
{
    switch (k) {
    case 0:
        return sub_04a410();
    case 1:
        return sub_04aff0();
    case 2:
        return sub_04b8f0();
    case 4:
        return sub_04c7a0();
    case 5:
        return sub_04cac0();
    case 6:
        return sub_04d790();
    case 7:
        return sub_04dbc0();
    case 8:
        return sub_04e750();
    case 9:
        return sub_04ea60();
    case 10:
        return sub_04ee80();
    case 12:
        return sub_04f5d0();
    case 13:
        return sub_04fd50();
    case 14:
        return sub_050110();
    case 15:
        return sub_050540();
    case 17:
        return sub_051c20();
    case 18:
        return sub_052550();
    case 19:
        return sub_052ca0();
    case 20:
        return sub_053230();
    case 21:
        return sub_053640();
    case 22:
        return sub_053980();
    case 23:
        return sub_053df0();
    case 24:
        return sub_054780();
    case 25:
        return sub_054c70();
    case 26:
        return sub_055120();
    case 27:
        return sub_055770();
    case 28:
        return sub_055d70();
    }
    return 0;
}

int object_value(signed char o);

/* The two functions share the tail "movsx eax,al" + the fall into object_value (0x29990,
   aligned as a jump target). */
int object_value_by_compact(signed char k)
{
    return object_value(object_of_kind(k));
}

int res_value(signed char k)
{
    return object_value(object_kind_of_res(k));
}

int object_value(signed char o)
{
    if (o != (signed char)-1)
        return object_table[o].value;
    return 0;
}

int resource_pool_get(void)
{
    return resource_pool;
}

void research_points_inc(void)
{
    research_points++;
    ui_post_event(0x4000, 3);
}

void research_points_add(int n)
{
    research_points += n;
    ui_post_event(0x4000, 3);
}

void resource_pool_add(int n)
{
    resource_pool += n;
    ui_post_event(0x4000, 2);
}

void resource_pool_spend(int n)
{
    int v;

    v = resource_pool - n;
    if (v <= 0)
        v = 0;
    resource_pool = v;
    ui_post_event(0x4000, 2);
}

int ru_get(void)
{
    return ru_amount;
}

void ru_spend(int n)
{
    if (n > ru_amount)
        ru_amount = 0;
    else
        ru_amount -= n;
}

char object_is_absent(signed char o)
{
    struct object *p;

    p = object_get(o);
    if (p)
        return p->where == -1;
    return 0;
}

void object_consume(signed char o)
{
    struct object *p;

    p = object_get(o);
    if (p) {
        p->where = -1;
        object_set_flag(o, 4, 1);
        ui_post_event(0x4000, 4);
    }
}

void object_mark_used(signed char o)
{
    struct object *p;

    p = object_get(o);
    if (p) {
        p->where = -2;
        ui_post_event(0x4000, 4);
    }
}

void object_assign_to_planet(short planet, signed char o)
{
    if (object_get(o) && colony_can_host_object(planet)) {
        play_sfx(0xF21, 1, 0);
        object_mark_used(o);
        colony_store_object(planet, o);
        object_table[o].where = planet;
    }
}

void save_chunk_objs(void)
{
    struct object_save s;
    int i;

    for (i = 0; i < 123; i++) {
        s.where = object_table[i].where;
        s.flags = object_table[i].flags;
        s.amount = object_table[i].amount;
        save_write_raw(&s, 8);
    }
}

void load_chunk_objs(void)
{
    struct object_save s;
    int i;

    for (i = 0; i < 123; i++) {
        load_read_raw(&s, 8);
        object_table[i].where = s.where;
        object_table[i].flags = s.flags;
        object_table[i].amount = s.amount;
    }
}
