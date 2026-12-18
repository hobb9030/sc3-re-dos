/* The fleet window of the system view, SC3.EXE 0x21620-0x2168F: fleet_grid_find_row. */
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
extern int dat_0e1f18[], dat_0e1e2c[], dat_0e1e30[], dat_0e1d44[];
extern int fleet_grid[6][5];            /* the fleet grid */
extern char dat_0e2448[6][5], fleet_grid_selected[6][5];

/* a row with exactly (MODE 1) or at least (MODE 2) as many free cells at its end as column COL
   needs */
int fleet_grid_find_row(int col, int mode)
{
    int found, need, r, j, free;

    found = -1;
    need = dat_0e1e30[col];
    for (r = 0; r < 6; r++) {
        free = 0;
        for (j = 4; j >= 0; j--) {
            if (fleet_grid[r][j] != 0)
                break;
            free++;
        }
        if (mode == 1 && free == need || mode == 2 && free >= need) {
            found = r;
            break;
        }
    }
    return found;
}
