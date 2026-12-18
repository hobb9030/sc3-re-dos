/* Interface events, SC3.EXE 0x15BA0-0x1603F: sub_015ba0, sub_015bc0, sub_015c10, sub_015ca0,
   sub_015ce0, sub_015d20, sub_015d30, ui_post_event, ui_wait_event, ui_get_event, sub_015fd0. */
#pragma pack(1)
struct point {
    short x, y;
};

struct ev {                         /* 0x14 bytes */
    int type;                       /* 1 key, 2 mouse moved, 4 button down, 8 button up, 0x80 ... */
    int key;                        /* +0x04: the key or the buttons */
    int f8;
    struct point pos;               /* +0x0C */
    int time;                       /* +0x10 */
};
#pragma pack()

extern int dat_0aef6c;              /* events queued */
extern struct ev dat_0e0980[128];
extern int (*dat_0aef70)(void);     /* an event source that takes over (a replay) */
extern int (*dat_0aef74)(int mask, struct ev *e);
extern int dat_0aef78, dat_0aef7c;
extern int dat_0aef80;              /* the mouse buttons of the last read */

int get_ticks(void);
int mouse_get_state(int *x, int *y);
void mouse_arm_button_wait(short b);
int key_pressed(void);
int key_get(void);
int mouse_moved(void);
void set_cursor_shape3(void);
void set_cursor_shape4(void);
void set_cursor_arrow(void);

void sub_015c10(struct ev *e, int k);
int ui_get_event(int mask, struct ev *e);

void sub_015ba0(int (*a)(void), int (*b)(int mask, struct ev *e), int c, int d)
{
    dat_0aef70 = a;
    dat_0aef74 = b;
    dat_0aef78 = c;
    dat_0aef7c = d;
}

void sub_015bc0(struct ev *e)
{
    int i;

    for (i = 0; i < dat_0aef6c; i++) {
        if (e->time < dat_0e0980[i].time)
            break;
    }
    sub_015c10(e, i);
}

void sub_015c10(struct ev *e, int k)
{
    int i;

    i = dat_0aef6c;
    if ((unsigned)i < 0x80) {
        dat_0aef6c = i + 1;
        for (; i > k; i--)
            dat_0e0980[i] = dat_0e0980[i - 1];
        dat_0e0980[k] = *e;
    }
}

void sub_015ca0(int type, int key, int f8, struct point pos, int t)
{
    struct ev e;

    e.type = type;
    e.key = key;
    e.f8 = f8;
    e.pos = pos;
    e.time = get_ticks() < t ? t : get_ticks();
    sub_015bc0(&e);
}

void sub_015ce0(int type)
{
    struct ev e;

    e.key = 0;
    e.f8 = 0;
    e.type = type;
    e.pos.x = 0;
    e.pos.y = 0;
    e.time = get_ticks() + 1000;
    sub_015bc0(&e);
}

char sub_015d20(void)
{
    return dat_0aef6c == 0;
}

char sub_015d30(struct ev *e)
{
    int i;

    for (i = 0; i < dat_0aef6c; i++) {
        if (e->type == dat_0e0980[i].type && e->key == dat_0e0980[i].key)
            return 1;
    }
    return 0;
}

void ui_post_event(int type, int key)
{
    struct ev e;
    int y, x;

    mouse_get_state(&x, &y);
    e.type = type;
    e.key = key;
    e.pos.x = x;
    e.f8 = 0;
    e.pos.y = y;
    e.time = get_ticks();
    if (e.type == 0x4000 && sub_015d30(&e))
        return;
    sub_015bc0(&e);
}

void ui_wait_event(void)
{
    struct ev e;

    while (!ui_get_event(8, &e))
        ;
}

int ui_get_event(int mask, struct ev *e)
{
    int r, i;
    int m[3];                       /* the buttons, y, x */

    r = 1;
    m[0] = mouse_get_state(&m[2], &m[1]);
    if ((mask & 0x7FF0) && dat_0aef6c && get_ticks() >= dat_0e0980[0].time) {
        *e = dat_0e0980[0];
        for (i = 0; i < dat_0aef6c - 1; i++)
            dat_0e0980[i] = dat_0e0980[i + 1];
        dat_0aef6c--;
    } else if (dat_0aef70 && dat_0aef70()) {
        r = dat_0aef74(mask, e);
    } else if ((mask & 4) && m[0] && !dat_0aef80) {
        mouse_arm_button_wait(m[0]);
        e->type = 4;
        e->pos.x = m[2];
        e->pos.y = m[1];
        e->key = m[0];
    } else if ((mask & 8) && !m[0] && dat_0aef80) {
        e->type = 8;
        e->pos.x = m[2];
        e->pos.y = m[1];
        e->key = dat_0aef80;
    } else if ((mask & 1) && key_pressed()) {
        e->type = 1;
        e->key = key_get();
    } else if ((mask & 2) && mouse_moved()) {
        e->type = 2;
        e->pos.x = m[2];
        e->pos.y = m[1];
        e->key = m[0];
    } else if ((mask & 8) && !m[0]) {
        e->type = 8;
        e->pos.x = m[2];
        e->pos.y = m[1];
        e->key = m[0];
    } else {
        r = 0;
        e->type = 0;
    }
    if (mask & 0xE)
        dat_0aef80 = m[0];
    return r;
}

int sub_015fd0(int t)
{
    struct ev e;
    int end;

    end = get_ticks() + t;
    if (t)
        set_cursor_shape3();
    else
        set_cursor_shape4();
    e.type = 0;
    for (;;) {
        if (t && get_ticks() >= end)
            break;
        if (ui_get_event(5, &e))
            break;
    }
    ui_wait_event();
    set_cursor_arrow();
    return e.type == 1 ? e.key : 0;
}
