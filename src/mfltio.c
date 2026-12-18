/* SC3.EXE 0x387E0-0x389BF: fleet_load_file, fleet_save_file. */
#define set_draw_origin set_draw_origin_short
#define fleet_slot_find_nearest fleet_slot_find_nearest_int
#include "mfleet.h"
#undef set_draw_origin
#undef fleet_slot_find_nearest
void set_draw_origin(int x, int y);  /* the original calls it without the prototype */

void fleet_load_file(int side, char *name)
{
    int fh;
    int sum;
    unsigned i, c;
    int n;

    fh = open_handle(name, dat_0a9080);
    sum = 0;
    if (fh != 0) {
        load_chunk_fleet_name(fh);
        melee_score[side] = 0;
        for (i = 0; i < 27; i++) {
            read_handle(fh, melee_player[side] + 1 + i, 2);
            sum += melee_player[side][i + 1];
        }
        melee_player[side][0] = sum;
        for (i = 0; i < 25; i++)
            melee_names[side][i] = -1;
        for (c = 0, n = 0; c < 27; c++) {
            for (i = 0; i < melee_player[side][c + 1]; i++) {
                melee_names[side][n] = c;
                n++;
                melee_score[side] += melee_class_info[c].cost;
            }
        }
        if (melee_score[side] != 0)
            dat_0c1690[side] = 1;
        close_handle(fh);
    }
}

void fleet_save_file(int side, char *name)
{
    int fh;
    int i;

    fh = open_handle(name, dat_0a9084);
    if (fh != 0) {
        save_chunk_fleet_name(fh);
        for (i = 0; i < 27; i++)
            write_handle(fh, melee_player[side] + 1 + i, 2);
        close_handle(fh);
    }
}
