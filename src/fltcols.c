/* The fleet window of the system view, SC3.EXE 0x21530-0x2161F: fleet_build_race_columns -
   the columns of the fleet window: the column arrays are written in the order race/escort
   flag/count, then the count of columns grows. */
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

/* the columns: race (dat_0e1f18), count (dat_0e1e30), escort (dat_0e1d48) */
void fleet_build_race_columns(struct sv_fleet *f)
{
    int cnt[0x3A];
    char avail[0x3A];
    int i, best, bi;
    struct sv_ship *s;
    char done;

    for (i = 0; i < 0x3A; i++) {
        cnt[i] = 0;
        avail[i] = 1;
    }
    for (s = f->ships; s; s = s->next)
        cnt[(s->kind ? 0x1D : 0) + s->type]++;
    fleet_column_count = 0;
    do {
        done = 1;
        best = 0;
        for (i = 0; i < 0x3A; i++) {
            if (cnt[i] && avail[i] && best < cnt[i]) {
                best = cnt[i];
                bi = i;
            }
        }
        if (best) {
            done = 0;
            avail[bi] = 0;
            dat_0e1f18[fleet_column_count] = bi % 0x1D;
            dat_0e1d48[fleet_column_count] = bi >= 0x1D;
            dat_0e1e30[fleet_column_count] = best;
            fleet_column_count++;
        }
    } while (!done);
}
