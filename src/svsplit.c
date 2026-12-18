/* The fleet window of the system view, SC3.EXE 0x21850-0x219DF: fleet_split_by_selection (a new
   fleet with the selected ships; for the player's fleet 0 with the flagship selected the
   unselected ships leave instead and fleet 0 is kept).
   The last 4 bytes (two compiler copies of the inner loop end in swapped stack slots) went with
   `unsigned n` and `s` declared between r and j (04.12, build/v/ss3/tyswp.py: a search over the
   types and the declaration order). n is only compared with 0 and passed on, so the type changes
   nothing but the order of the compiler's temporary lists. Before that, 23-24.11: loop and
   if/else forms, separate loop variables and pointers, nested ifs, `continue`, goto,
   permute.py - the copies stayed swapped. */

#pragma pack(1)
struct sv_ship {
    signed char type;                   /* +0x00: 3 the flagship */
    signed char crew;
    unsigned char b2;
    unsigned char kind;                 /* +0x03: 1 escort */
    struct sv_ship *next;               /* +0x04 */
};
#pragma pack()

extern struct sv_ship *fleet_grid[6][5];    /* the fleet grid */
extern char dat_0e2448[6][5], fleet_grid_selected[6][5];

int fleet_duplicate(int n);
void fleet_move_ship(int from, int to, struct sv_ship *s);
void system_view_refresh_fleet_window(int fleet);

/* a new fleet with the selected ships of fleet N; when the selection of the player's fleet (0)
   holds the flagship (type 3), the unselected ships leave instead and N is returned */
int fleet_split_by_selection(unsigned n)
{
    int r;
    struct sv_ship *s;
    int j;
    int nf;
    char flag;

    flag = 0;
    if (n == 0) {
        for (r = 0; r < 6; r++) {
            for (j = 0; j < 5; j++) {
                s = fleet_grid[r][j];
                if (s && fleet_grid_selected[r][j] && s->type == (signed char)3)
                    flag = 1;
            }
        }
    }
    nf = fleet_duplicate(n);
    if (flag) {
        for (r = 0; r < 6; r++) {
            for (j = 0; j < 5; j++) {
                s = fleet_grid[r][j];
                if (s && !fleet_grid_selected[r][j])
                    fleet_move_ship(n, nf, s);
            }
        }
        nf = n;
    } else {
        for (r = 0; r < 6; r++) {
            for (j = 0; j < 5; j++) {
                s = fleet_grid[r][j];
                if (s && fleet_grid_selected[r][j])
                    fleet_move_ship(n, nf, s);
            }
        }
    }
    system_view_refresh_fleet_window(n);
    return nf;
}
