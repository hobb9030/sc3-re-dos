/* The fleet editor of HyperMelee, SC3.EXE 0x39A50-0x39FFF: melee_fleet_list_navigate - the
   catalogue scrolls while its arrow button dir (1 up, 2 down) is held: every 80 ms by a step
   that grows by 2 up to 12 pixels. A key, or the mouse leaving the arrow, stops it; then the
   catalogue slows down (steps of dat_0c18f6, a multiple of 4 less each time) so as to stop on a
   row boundary. Esc returns 0x1B at once, Enter returns 0xD when the highlight is on a ship
   (dat_0e5fe6); otherwise the result is the key that stopped it (Enter or a cursor key) or 0.
   Rewrite round (24.11): 324 -> 120 differing lines (--exact). Found: switch (ev.type) around the
   key switch; Esc/Enter "goto done" to the final return ev.key (the original reloads ev.key there
   instead of reusing the switch register); if/else calls for the 9/10 and 7/8 pictures (no
   setcc); mx = ev.x, my = ev.y copied to unsigned short locals before the hit-test loops (the
   original's 32-bit copies to [ebp-0xc]/[ebp-8]); no base local - the loop bounds are written
   out (base is a compiler temp); d = dat_0c18f6[...] first, then two statements for rest
   (short), (dir == 1 ? 0x23 - off : off + 0x23) % 0x23.
   Left: stop and rest get edi instead of esi (and the switch temps the other way round), so
   most remaining lines are register names; frame 0x38 instead of 0x34 (an extra temp for the
   ?: argument in the slowing loop).
   Tried (rewrite round, 24.11): stop as int/unsigned/unsigned short/char, rest unsigned short,
   for(;;)+break and while instead of do-while, key = ev.key switch copy; search.py --decls (900
   orders, best kept); permute.py 8 rounds. */
#include "../mfleet.h"

#pragma pack(1)
struct ev {
    unsigned type;                  /* 1 key, 2 mouse move */
    unsigned key;
    int f8;
    unsigned short x, y;            /* +0x0C */
    int f10;
};
#pragma pack()

extern short dat_0e5fe4;            /* the scroll step */
extern short dat_0e5fe6;            /* the highlighted button */
extern unsigned short dat_0c18f6[]; /* the slowing distance of each step / 4 */

int get_ticks(void);
int ui_get_event(int mask, struct ev *e);
void sfx_stop(short n);
void ui_widget_draw_label(short i, short color);
void fleet_catalogue_scroll(short n, short x1, short y1, short x2, short y2);

unsigned melee_fleet_list_navigate(unsigned short dir)
{
    unsigned short i;
    int t;
    unsigned short mx;
    short stop;
    unsigned short my;
    short rest;
    struct ev ev;
    unsigned short d;

    dat_0e5fe4 = 2;
    melee_catalogue_offset = 0;
    draw_begin();
    if (dir == 1)
        draw_picture_id(9);
    else
        draw_picture_id(10);
    draw_end();
    play_sfx(0xF1D, 0, 0);
    stop = 0;
    do {
        t = get_ticks() + 0x50;
        draw_begin();
        ui_get_event(3, &ev);
        switch (ev.type) {
        case 1:
            switch (ev.key) {
            case 0x1B:
                goto done;
            case 0xD:
                if (dat_0e5fe6 >= ui_button_count - melee_catalogue_buttons + 5)
                    goto done;
            case 0x147:
            case 0x148:
            case 0x149:
            case 0x14B:
            case 0x14D:
            case 0x14F:
            case 0x150:
            case 0x151:
                stop = 1;
            }
            break;
        case 2:
            stop = 1;
            mx = ev.x;
            my = ev.y;
            for (i = ui_button_count - melee_catalogue_buttons + 1; i <= ui_button_count - melee_catalogue_buttons + 2; i++)
                if (mx >= ui_button_bar[i].x && mx <= ui_button_bar[i].x + ui_button_bar[i].w &&
                    my >= ui_button_bar[i].y && my <= ui_button_bar[i].y + ui_button_bar[i].h) {
                    if (i == dir + (ui_button_count - melee_catalogue_buttons))
                        stop = 0;
                    break;
                }
            break;
        }
        fleet_catalogue_scroll(dir == 1 ? dat_0e5fe4 : -dat_0e5fe4, 0x259, 0x15, 0x27C, 0x109);
        while (get_ticks() < t && !stop) {
            draw_end();
            draw_begin();
            ui_get_event(3, &ev);
            switch (ev.type) {
            case 1:
                switch (ev.key) {
                case 0x1B:
                    goto done;
                case 0xD:
                    if (dat_0e5fe6 >= ui_button_count - melee_catalogue_buttons + 5)
                        goto done;
                case 0x147:
                case 0x148:
                case 0x149:
                case 0x14B:
                case 0x14D:
                case 0x14F:
                case 0x150:
                case 0x151:
                    stop = 1;
                }
                break;
            case 2:
                stop = 1;
                mx = ev.x;
                my = ev.y;
                for (i = ui_button_count - melee_catalogue_buttons - 6; i <= ui_button_count - melee_catalogue_buttons + 2; i++)
                    if (mx >= ui_button_bar[i].x && mx <= ui_button_bar[i].x + ui_button_bar[i].w &&
                        my >= ui_button_bar[i].y && my <= ui_button_bar[i].y + ui_button_bar[i].h) {
                        if (i == dir + (ui_button_count - melee_catalogue_buttons))
                            stop = 0;
                        break;
                    }
                break;
            }
        }
        dat_0e5fe4 = dat_0e5fe4 + 2 < 0xC ? dat_0e5fe4 + 2 : 0xC;
        draw_end();
    } while (!stop);
    draw_begin();
    if (dir == 1)
        draw_picture_id(7);
    else
        draw_picture_id(8);
    ui_widget_draw_label(ui_button_count - melee_catalogue_buttons + dir, 0x1E);
    draw_end();
    dat_0e5fe4 = (dat_0e5fe4 / 2 + 1) / 2 * 4;
    d = dat_0c18f6[dat_0e5fe4 / 4];
    rest = (d - (dir == 1 ? 0x23 - melee_catalogue_offset : melee_catalogue_offset + 0x23) % 0x23 + 0x23) % 0x23;
    rest = (0x23 - rest) % 0x23;
    draw_begin();
    while (dat_0e5fe4) {
        t = get_ticks() + 0x1E;
        fleet_catalogue_scroll(dir == 1 ? dat_0e5fe4 : -dat_0e5fe4, 0x259, 0x15, 0x27C, 0x109);
        while (get_ticks() < t) {
            draw_end();
            draw_begin();
        }
        if (rest >= dat_0e5fe4)
            rest -= dat_0e5fe4;
        else if (rest == dat_0e5fe4)
            rest ^= dat_0e5fe4;
        else {
            dat_0e5fe4 = dat_0e5fe4 - 4 > 0 ? dat_0e5fe4 - 4 : 0;
            if (rest < 4 && dat_0e5fe4 == 0) {
                dat_0e5fe4 = rest;
                rest = 0;
            }
        }
        draw_end();
        draw_begin();
    }
    fleet_catalogue_draw_rows(melee_catalogue_top[melee_edit_side]);
    draw_end();
    sfx_stop(0xF1D);
    fleet_catalogue_update_row_labels();
    if (ev.type == 1 && (ev.key == 0x148 || ev.key == 0x150 || ev.key == 0xD || ev.key == 0x14B ||
        ev.key == 0x14D || ev.key == 0x147 || ev.key == 0x149 || ev.key == 0x151 || ev.key == 0x14F))
done:
        return ev.key;
    return 0;
}
