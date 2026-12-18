/* The battle scene, SC3.EXE 0x3FBE0-0x3FE03: melee_frame_step - one frame of a battle: the
   controls and hot keys, the bars of the ships when a queue changed, then the scene (the flat
   view or the 3D one), waiting for the frame time (40 ms, or none when dat_0c1206 is set) and
   showing it. With n == 0 a frame that comes late is skipped once (nothing drawn, the result is
   1). In mode 5 with the radar off the changed rows are shown, the top bar (rows 0..23) with
   them. */
#include "mship.h"

extern char dat_0c2204;             /* a queue changed */
extern char dat_0c1982;             /* the last frame was skipped */
extern int dat_0c1984;              /* the time of the next frame */
extern char dat_0c1206;             /* no frame timing */
extern short dat_0c197c;            /* the 3D view is on */
extern char dat_0c1978;             /* the radar is drawn */
extern short dat_0c198e;
extern short dat_0c1990, dat_0c1992; /* the rows changed by the last frame */
extern int graphics_mode;
extern short dirty_top, dirty_bottom;

void melee_get_player_ships(struct mobj **a, struct mobj **b);
void melee_hotkey_handler(struct mobj *a, struct mobj *b);
void melee_draw_hud_ships(short n);
void melee_camera_iso_update(struct mobj *a, struct mobj *b);
void melee_render_2d_scene(struct mobj *a, struct mobj *b);
void draw_begin(void);
void draw_end(void);
int get_ticks(void);
int set_color(short c);
int fill_rect_engine(short x1, short y1, short x2, short y2, short flags);
void mark_dirty_rows(short y1, short y2);
void mark_dirty_rows_merge(short y1, short y2);
void present_screen(void);
void present_screen_cursor(void);
void set_clip_rect(short x1, short y1, short x2, short y2);

char melee_frame_step(short n)
{
    struct mobj *a, *b;
    short y1, y2;

    melee_get_player_ships(&a, &b);
    melee_hotkey_handler(a, b);
    if (dat_0c2204) {
        draw_begin();
        melee_draw_hud_ships(0);
        melee_draw_player_crew_bar(0);
        melee_draw_player_crew_bar(1);
        draw_end();
    }
    if (!dat_0c1982 && n == 0 && get_ticks() >= dat_0c1984) {
        dat_0c1982 = 1;
        if (dat_0c1206)
            dat_0c1984 = get_ticks();
        else
            dat_0c1984 = get_ticks() + 0x28;
    } else {
        dat_0c1982 = n;
        if (dat_0c197c)
            melee_camera_iso_update(a, b);
        else {
            if (!dat_0c1978 && !dat_0c198e) {
                set_color(0);
                fill_rect_engine(0, 0x18, 0x27F, 0x1DF, 2);
            }
            melee_render_2d_scene(a, b);
        }
        while (get_ticks() < dat_0c1984)
            ;
        if (dat_0c1206)
            dat_0c1984 = get_ticks();
        else
            dat_0c1984 = get_ticks() + 0x28;
        if (dat_0c198e && graphics_mode == 5) {
            y1 = dirty_top < dat_0c1990 ? dirty_top : dat_0c1990;
            y2 = dirty_bottom > dat_0c1992 ? dirty_bottom : dat_0c1992;
            dat_0c1990 = dirty_top;
            dat_0c1992 = dirty_bottom;
            if (y1 < 0x18) {
                mark_dirty_rows(y1, y2);
                mark_dirty_rows_merge(0, 0x18);
                present_screen();
                mark_dirty_rows(y1 < 0 ? 0 : y1, y2 > 0x14 ? 0x14 : y2);
                present_screen_cursor();
            } else {
                mark_dirty_rows(y1, y2);
                present_screen();
            }
        } else
            present_screen_cursor();
    }
    set_clip_rect(0, 0, 0x27F, 0x1DF);
    if (dat_0c1978) {
        set_color(0);
        fill_rect_engine(0, 0x18, 0x27F, 0x1DF, 2);
    }
    return dat_0c1982;
}
