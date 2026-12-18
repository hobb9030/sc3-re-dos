/* The fleet window of the system view, SC3.EXE 0x21740-0x2184F: fleet_grid_clear,
   fleet_grid_clear_selection, fleet_grid_partial_selection. */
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

void fleet_grid_clear(char all)
{
    int r, j;

    if (all) {
        sv_window_mode = 0;
        sv_window_fleet = -1;
    }
    for (r = 0; r < 6; r++) {
        for (j = 0; j < 5; j++) {
            fleet_grid[r][j] = 0;
            dat_0e2448[r][j] = 0;
            fleet_grid_selected[r][j] = 0;
        }
    }
}

void fleet_grid_clear_selection(void)
{
    int r, j;

    for (r = 0; r < 6; r++)
        for (j = 0; j < 5; j++)
            fleet_grid_selected[r][j] = 0;
}

/* some ships of the grid are selected and some are not */
char fleet_grid_partial_selection(void)
{
    int r, j, sel, unsel;

    sel = 0;
    unsel = 0;
    for (r = 0; r < 6; r++) {
        for (j = 0; j < 5; j++) {
            if (fleet_grid[r][j]) {
                if (fleet_grid_selected[r][j])
                    sel++;
                else
                    unsel++;
            }
        }
    }
    return sel && unsel;
}
