/* SC3.EXE 0x311F0-0x3169F: melee_player_choice_loop. */
#pragma pack(1)
struct choice_rows {
    unsigned short y[2][3];
};
struct player_input {               /* 5 bytes */
    void *buttons;
    unsigned char kind;
};
#pragma pack()

extern struct choice_rows choice_rows;
extern unsigned char player_category[2];
extern char dat_0c15f4[2], dat_0c15f6[2], dat_0c15f8[2];
extern struct player_input player_input[2];

void set_draw_origin(int x, int y);   /* no prototype in the original */
int draw_picture_id(unsigned id);

char melee_player_choice_loop(unsigned short p, unsigned short sel, char draw)
{
    struct choice_rows rows;
    unsigned short k;
    char hit;

    rows = choice_rows;
    hit = 0;
    for (k = 0; k < 3; k++) {
        if (draw)
            set_draw_origin(p ? 0x25A : 0x25A, rows.y[p][k]);   /* the same x for both players */
        switch (player_category[p]) {
        case 0:
            switch (k) {
            case 0:
            if (sel == (p ? 5 : 0) + k + 1)
                hit = dat_0c15f4[p] == (char)1;
            if (draw)
                draw_picture_id(dat_0c15f4[p] == (char)1 ? 0xE : 0x17);
                break;
            case 1:
            if (sel == (p ? 5 : 0) + k + 1)
                hit = dat_0c15f4[p] == (char)2;
            if (draw)
                draw_picture_id(dat_0c15f4[p] == (char)2 ? 0xF : 0x18);
                break;
            case 2:
                if (player_input[1 - p].kind == (char)3) {
                    if (draw)
                        draw_picture_id(0x20);
                } else {
                if (sel == (p ? 5 : 0) + k + 1)
                    hit = dat_0c15f4[p] == (char)3;
                if (draw)
                    draw_picture_id(dat_0c15f4[p] == (char)3 ? 0x10 : 0x19);
                }
                break;
            }
            break;
        case 1:
            switch (k) {
            case 0:
            if (sel == (p ? 5 : 0) + k + 1)
                hit = dat_0c15f6[p] == (char)5;
            if (draw)
                draw_picture_id(dat_0c15f6[p] == (char)5 ? 0x14 : 0x1D);
                break;
            case 1:
            if (sel == (p ? 5 : 0) + k + 1)
                hit = dat_0c15f6[p] == (char)6;
            if (draw)
                draw_picture_id(dat_0c15f6[p] == (char)6 ? 0x15 : 0x1E);
                break;
            case 2:
            if (sel == (p ? 5 : 0) + k + 1)
                hit = dat_0c15f6[p] == (char)7;
            if (draw)
                draw_picture_id(dat_0c15f6[p] == (char)7 ? 0x16 : 0x1F);
                break;
            }
            break;
        case 2:
            switch (k) {
            case 0:
            if (sel == (p ? 5 : 0) + k + 1)
                hit = dat_0c15f8[p] == (char)2;
            if (draw)
                draw_picture_id(dat_0c15f8[p] == (char)2 ? 0x13 : 0x1C);
                break;
            case 1:
            if (sel == (p ? 5 : 0) + k + 1)
                hit = dat_0c15f8[p] == (char)3;
            if (draw)
                draw_picture_id(dat_0c15f8[p] == (char)3 ? 0x11 : 0x1A);
                break;
            case 2:
            if (sel == (p ? 5 : 0) + k + 1)
                hit = dat_0c15f8[p] == (char)1;
            if (draw)
                draw_picture_id(dat_0c15f8[p] == (char)1 ? 0x12 : 0x1B);
                break;
            }
            break;
        }
    }
    if (draw)
        set_draw_origin(0, 0);
    return hit;
}
