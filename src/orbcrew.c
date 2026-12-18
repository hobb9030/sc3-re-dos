/* The orbit view, SC3.EXE 0x1E2C0-0x1E3BF: orbit_draw_crew_counters - the crew counters of the
   orbit window (`short i` compared as unsigned, the widget box adjusted right after it is read). */
#include "orbdraw.h"

void orbit_draw_crew_counters(void)
{
    char text[20];
    char buf[12];
    int y2;
    short i;
    signed char id;
    struct widget2 *w;
    struct object *o;
    int x1, x2;
    int y;

    for (i = 0; (unsigned)i < 17; i++) {
        w = widget2_ptr_checked(i + 0x11);
        x1 = w->x1;
        x2 = w->x2;
        y2 = w->y2 - 1;
        x1++;
        x2--;
        id = orbit_crew_items[i];
        o = object_get(id);
        if (o != 0 && o->pic != 0) {
            load_font(2);
            y = y2 - cursor_h;
            set_color(0);
            fill_rect(2, x1, y, x2, y2);
            set_text_colors(0xF, -1);
            itoa(o->count, buf, 10);
            strcpy(text, buf);
            set_text_pos(x2 - text_width(text), y2 - cursor_h + 1);
            draw_text(text);
        }
    }
}
