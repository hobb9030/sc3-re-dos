/* SC3.EXE 0x3A000-0x3A17F: fleet_slot_find_nearest. */
#define set_draw_origin set_draw_origin_short
#define fleet_slot_find_nearest fleet_slot_find_nearest_int
#include "mfleet.h"
#undef set_draw_origin
#undef fleet_slot_find_nearest
void set_draw_origin(int x, int y);  /* the original calls it without the prototype */

short fleet_slot_find_nearest(short skip, short x, short y, short dx, short dy)
{
    short i;
    short found;
    short ay;
    short ax;
    unsigned best;
    unsigned d;

    if (melee_player[melee_edit_side][0] != 0) {
        found = -1;
        best = 0x9BB42;
        for (i = 0; i < 25; i++) {
            if (i == skip)
                continue;
            if (melee_names[melee_edit_side][i] < 0)
                continue;
            if (dx != 0) {
                if (dx > 0) {
                    if (x >= melee_slot_pos[i].x)
                        continue;
                } else if (x <= melee_slot_pos[i].x)
                    continue;
                ax = abs(x - melee_slot_pos[i].x) * 2;
            } else
                ax = abs(x - melee_slot_pos[i].x);
            if (dy != 0) {
                if (dy > 0) {
                    if (y >= melee_slot_pos[i].y)
                        continue;
                } else if (y <= melee_slot_pos[i].y)
                    continue;
                ay = abs(y - melee_slot_pos[i].y) * 2;
            } else
                ay = abs(y - melee_slot_pos[i].y);
            d = ax * ax + ay * ay;
            if (d < best) {
                found = i;
                best = d;
            }
        }
        return found;
    }
    return -1;
}
