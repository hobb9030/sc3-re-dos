/* The fleet window of the system view, SC3.EXE 0x21690-0x2173F: fleet_grid_find_slot
   (res = -1 at the top of each pass of the start loop). */
#pragma pack(1)
struct sv_ship {
    signed char type;                   /* +0x00 */
    signed char crew;
    unsigned char b2;
    unsigned char kind;                 /* +0x03: 1 escort */
    struct sv_ship *next;               /* +0x04 */
};
struct sv_fleet {
    char pad[0x2C];
    struct sv_ship *ships;              /* +0x2C */
};
#pragma pack()

extern unsigned char sv_window_mode;
extern int sv_window_fleet, fleet_column_count;
extern int dat_0e1f18[], dat_0e1e2c[], dat_0e1e30[], dat_0e1d44[], dat_0e1d48[];
extern int fleet_grid[6][5];            /* the fleet grid */
extern char dat_0e2448[6][5], fleet_grid_selected[6][5];

/* the first of enough empty rows in a row for column COL */
int fleet_grid_find_slot(int col)
{
    int used[6];
    int rows;
    int r;
    int start;
    int end;
    int j;
    int k;
    int res;

    rows = (dat_0e1e30[col] - 1) / 5 + 1;
    for (r = 0; r < 6; r++) {
        used[r] = 0;
        for (j = 0; j < 5; j++) {
            if (fleet_grid[r][j] != 0) {
                used[r] = 1;
                break;
            }
        }
    }
    for (start = 0, end = rows - 1; start < 6; start++, end++) {
        res = -1;
        if (end <= 6) {
            res = start;
            for (k = start; k <= end; k++) {
                if (used[k] != 0) {
                    res = -1;
                    break;
                }
            }
        }
        if (res != -1)
            break;
    }
    return res;
}
