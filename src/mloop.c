/* The battle, SC3.EXE 0x2F910-0x2FCFF: game_main_loop - a HyperMelee battle. The first time
   (melee_state 0) the LEGEND.INI keys PALETTE, NOMASK and SELECT are read and the battle
   settings get their defaults; with less than 2 or 3 MB of free memory two economy flags are
   set. Then round after round: after a pause the two ships are respawned, else the ships of the
   round are launched (over a link the sides exchange their devices), and the frames run until
   the battle is not paused any more. Matched (24.11) with the side passed as `k ? 2 : 1` (not
   `(k != 0) + 1`): the same code for that call, but fewer temporaries move the handler of the
   copy loop further down from ebx to edx. */
#pragma pack(1)
struct mship {
    unsigned short cls;
    char pad2[0x2D];
    void *pre;                      /* +0x2F */
    char pad33[0xC];
    void *input;                    /* +0x3F */
};
struct player_input {               /* 5 bytes */
    void *buttons;
    char kind;                      /* +0x04: 1-3 human, 4 remote, 5-7 computer */
};
#pragma pack()

extern short link_active, dat_0c28bc;
extern char link_kind;
extern unsigned short dat_0f84da;   /* this side of a link */
extern char melee_paused, melee_lockstep_off;
extern unsigned short melee_state, melee_count_a, melee_count_b, melee_scale;
extern unsigned short dat_0c1214, dat_0c1216, dat_0c1210;
extern char dat_0c1206, dat_0c1207, dat_0c1200, dat_0c1201;
extern char dat_115319, dat_11531a, dat_11531b;
extern short dat_0c198e;
extern short melee_device[2];
extern struct mship *melee_fleet[2];
extern struct mship *melee_ship_defs[];
extern struct player_input player_input[2];
extern char dat_0a8990[];           /* "PALETTE" */
extern char dat_0a8998[];           /* "NOMASK" */
extern char dat_0a89a0[];           /* "SELECT" */

void hide_mouse_cursor(void);
void sfx_stop(short n);
void melee_play_battle_music(void);
int ini_get_fallback(char *key, int index, char *out, int outmax);
void sub_06e910(int n);
int read_picture_header(int id);
unsigned mem_total_free(unsigned min);
void rng_seed_from_time(void);
void melee_object_pool_init(void);
void commit_palette(void);
char net_sync_control_state(char master);
void *melee_spawn_ship(struct mship *s, unsigned short player);
void melee_swap_player_state(void);
struct mship *melee_launch_next_ship(int side, short lost);
char net_exchange_player_device(char send_first, char one_way);
char melee_start_round(struct mship **ships);
int net_link_abort(unsigned char a, char show);
void set_cursor_arrow(void);
int net_link_open(void);
char net_melee_ready_handshake(char first);
void key_flush(void);
void melee_redraw_scene(void);
void game_frame_update(struct mship **ships);
unsigned char joy_buttons(int mask);
void mouse_wait_release(void);

void game_main_loop(void)
{
    int i;
    unsigned short k;
    int v;
    struct mship *s;

    hide_mouse_cursor();
    sfx_stop(-1);
    melee_play_battle_music();
    if (melee_state == 0) {
        v = ini_get_fallback(dat_0a8990, 1, 0, 0);
        if (v >= 0)
            sub_06e910((unsigned char)v);
        if (ini_get_fallback(dat_0a8998, 0, 0, 0) != -1)
            dat_0c198e = 0;
        if (ini_get_fallback(dat_0a89a0, 0, 0, 0) != -1)
            dat_0c1207 = 1;
        dat_0c1214 = 4;
        dat_0c1216 = 400;
        dat_0c1206 = 0;
        melee_count_a = 5;
        melee_count_b = 1;
        dat_0c1210 = 100;
        melee_scale = 100;
    }
    read_picture_header(0);
    dat_11531b = 0;
    dat_11531a = 0;
    dat_115319 = 0;
    if (mem_total_free(0x10) < 2000000) {
        dat_0c1200 = 1;
        dat_0c1201 = 1;
    } else if (mem_total_free(0x10) < 3000000)
        dat_0c1200 = 1;
    if (melee_state == 0) {
        if (link_active)
            melee_lockstep_off = 0;
        rng_seed_from_time();
        melee_object_pool_init();
    }
    commit_palette();
    do {
        if (melee_paused) {
            net_sync_control_state(link_kind == (char)3 ? dat_0f84da == 0 : dat_0f84da);
            for (i = 0; i < 2; i++) {
                melee_fleet[i]->pre = melee_ship_defs[melee_fleet[i]->cls - 1]->pre;
                melee_spawn_ship(melee_fleet[i], i);
            }
        }
        if (!melee_paused) {
            if (melee_state) {
                if (link_active && !dat_0c28bc && player_input[dat_0f84da != 0].kind != (char)4)
                    melee_swap_player_state();
                for (k = 0; k < 2; k++) {
                    if (melee_device[k] == -1) {
                        s = melee_launch_next_ship(k ? 2 : 1, 0);
                        if (!s)
                            goto out;
                        if (melee_fleet[k] == 0)
                            melee_fleet[k] = s;
                        if (melee_state == 2) {
                            if (link_active)
                                net_exchange_player_device(link_kind == (char)3 ? dat_0f84da == 0 : dat_0f84da, 0);
                            break;
                        }
                    }
                }
                for (k = 0; k < 2; k++)
                    if (melee_fleet[k])
                        melee_fleet[k]->input = player_input[k].buttons;
            } else if (player_input[0].kind == (char)4 || player_input[1].kind == (char)4) {
                if (!link_active) {
                    if (!net_link_open()) {
                        net_link_abort(0, 0);
                        goto flush;
                    }
                } else if (!net_melee_ready_handshake((char)dat_0f84da)) {
                    net_link_abort(0, 0);
                    key_flush();
                    set_cursor_arrow();
                    return;
                }
            }
        }
        if (!melee_paused && melee_state == 0 && !melee_start_round(melee_fleet)) {
            if (melee_state == 0 && link_active) {
                net_link_abort(0, 0);
                set_cursor_arrow();
                return;
            }
            goto out;
        }
        melee_play_battle_music();
        melee_redraw_scene();
        game_frame_update(melee_fleet);
    } while (melee_paused);
    while (joy_buttons(0xF0))
        ;
    mouse_wait_release();
flush:
    key_flush();
out:
    set_cursor_arrow();
}
