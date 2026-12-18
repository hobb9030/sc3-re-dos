/* The battle scene, SC3.EXE 0x3EF00-0x3EFFF: redrawing the play area (the 3D grid or the 2D view,
   the ships of the HUD, the crew bars of the two players), a time in milliseconds as hh:mm:ss.t. */
#pragma pack(1)
struct mobj {
    char pad0[8];
    struct mobj *next;              /* +0x08 */
    char padc[0x10];
    unsigned short flags;           /* +0x1C */
    char pad1e[2];
    short wait;                     /* +0x20 */
    char pad22[0x29];
    char frame_due;                 /* +0x4B */
};
#pragma pack()

extern short dat_0c197c;              /* the 3D view is on */
extern char melee_paused;
extern char dat_0e8014[];           /* the time string */
extern char dat_0a96ac[];           /* "%02d:%02d:%02d.%d" */

void draw_begin(void);
void draw_end(void);
void set_draw_origin(short x, short y);
int set_color(short c);
int fill_rect_engine(short x1, short y1, short x2, short y2, short flags);
void melee_grid_clear_checked(void);
void melee_view_reset(void);
void melee_draw_hud_ships(short n);
void melee_draw_player_crew_bar(unsigned short player);
void net_nop(void);
int sprintf(char *buf, char *fmt, ...);

void melee_redraw_scene(void)
{
    draw_begin();
    set_draw_origin(0, 0);
    set_color(0);
    fill_rect_engine(0, 0x18, 0x27F, 0x1DF, 2);
    melee_grid_clear_checked();
    if (dat_0c197c != 0)
        melee_view_reset();
    melee_draw_hud_ships(0);
    if (!melee_paused) {
        melee_draw_player_crew_bar(0);
        melee_draw_player_crew_bar(1);
    } else
        net_nop();
    draw_end();
}

char *melee_time_string(int ms)
{
    int h, m, sec, t;

    h = ms / 3600000;
    m = ms % 3600000 / 60000;
    sec = ms % 60000 / 1000;
    t = ms % 1000 / 100;
    sprintf(dat_0e8014, dat_0a96ac, h, m, sec, t);
    return dat_0e8014;
}
