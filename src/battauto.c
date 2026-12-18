/* Fleets, SC3.EXE 0x2CC00-0x2CD9F: battle_autoresolve - the automatic battle of two fleets by
   battle_matrix. The matrix cell is an `unsigned char` local (registers of row and column);
   the declaration order places the slots of the two sides. */
#include <stdlib.h>
#include <string.h>
#include "fleet.h"

void battle_autoresolve(int a, int b)
{
    struct ship *s;
    unsigned char v;
    int i;
    int turn;
    signed char ra;
    struct fleet *fb;
    signed char rb;
    struct ship *sa;
    int best;
    int nb;
    int k;
    int na;
    struct ship *sb;
    struct fleet *fa;

    fa = fleet_get(a);
    fb = fleet_get(b);
    if (!fa || !fb)
        return;
    na = fa->count;
    nb = fb->count;
    k = sub_06171c() % na;
    sa = fa->ships;
    while (k-- > 0)
        sa = sa->next;
    ra = sa->type;
    turn = 2;
    while (na && nb) {
        if (turn == 2) {
            best = -1;
            s = fb->ships;
            for (i = 0; i < nb; i++) {
                v = battle_matrix[s->type][ra];
                if (v > best) {
                    best = v;
                    sb = s;
                }
                s = s->next;
            }
            rb = sb->type;
        } else {
            best = -1;
            s = fa->ships;
            for (i = 0; i < na; i++) {
                v = battle_matrix[s->type][rb];
                if (v > best) {
                    best = v;
                    sa = s;
                }
                s = s->next;
            }
            ra = sa->type;
        }
        if (battle_duel_round(sa, sb)) {
            ship_remove(a, sa);
            na--;
            turn = 1;
        } else {
            ship_remove(b, sb);
            nb--;
            turn = 2;
        }
    }
    if (nb) {
        fleet_destroy(a);
        system_view_refresh_fleet_window(b);
    } else {
        system_view_refresh_fleet_window(a);
        fleet_destroy(b);
    }
}
