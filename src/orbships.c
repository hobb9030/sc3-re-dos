/* SC3.EXE 0x1E3C0-0x1E60F: orbit_draw_ship_counters, race_colony_icon, race_digsite_icon. */
#include "orbdraw.h"


void orbit_draw_ship_counters(void)
{
    char max[12];
    char crew[12];
    char text[20];
    short row;
    short i;
    signed char m;
    signed char id;
    struct widget2 *w;
    int x1, x2, y2;
    struct ship *s;

    for (row = 0; row < 2; row++)
        for (i = 0; i < 17; i++) {
            w = widget2_ptr_checked(i + 0x22 + row * 17);
            x2 = w->x2 - 1;
            x1 = w->x1 + 1;
            y2 = w->y2 - 1;
            id = orbit_slot_object[row][i];
            if (object_get(id) != 0 && (s = orbit_slot_ship[row][i]) != 0) {
                m = res_dispatch(s->type, s->level);
                load_font(2);
                {
                int y = y2 - cursor_h;
                set_color(0);
                fill_rect(2, x1, y, x2, y2);
                }
                set_text_colors(0xF, -1);
                itoa(s->crew, crew, 10);
                strcpy(text, crew);
                itoa(m, max, 10);
                strcat(text, dat_0a6144);
                strcat(text, max);
                set_text_pos(x2 - text_width(text), y2 - cursor_h + 1);
                draw_text(text);
            }
        }
}

unsigned race_colony_icon(signed char race)
{
    switch (race_get_kind(race)) {
    case 1:
        return 0xC80153;
    case 2:
        return 0xC80154;
    case 3:
        return 0xC80155;
    case 0:
    default:
        return 0xC80152;
    }
}

unsigned race_digsite_icon(signed char race)
{
    switch (race_get_kind(race)) {
    case 1:
        return 0xC80157;
    case 2:
        return 0xC80158;
    case 3:
        return 0xC80159;
    case 0:
    default:
        return 0xC80156;
    }
}
