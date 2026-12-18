/* Draft: game_frame_update, SC3.EXE 0x2EAA0-0x2EEBF (start of the module of the main loop and the
   menus): ending a battle, and the frame loop of a battle (network packets, collisions, world,
   frame, input of the players; every other frame over a slow link), the ship selection after
   a ship dies.
   State (24.11): 19 differing lines - the byte register of the zero stored to melee_quit,
   melee_abort, melee_player[0].active, dat_0c282e/melee_state (bh/ch/cl/dl in the original,
   the other half here) and the registers of the strength-reduced pointers of the roster loop.
   Rewrite round (24.11): `short sel, sel2` (sel at the lower slot, 25 -> 22 lines), then the
   declaration order below (best of all 720, 22 -> 19). Tried: i as int/short/unsigned short/
   a second variable, braces, `!= 0`, a local for the fleet count in the roster loop, (char)/
   (short) casts and the order of the zero stores. */

#pragma pack(1)
struct melee_player {               /* 0x38 bytes */
    short active;                   /* +0x00 */
    char pad2[6];
    short f8;                       /* +0x08 */
    char pada[0x2E];
};

struct melee_fleet {
    char pad[0x2B];
    unsigned char count;            /* +0x2B */
};
#pragma pack()

extern short link_active, dat_0c28bc;
extern char link_kind, dat_0c282e;
extern char melee_paused, melee_lockstep_off, melee_abort, dat_0c1205, melee_quit;
extern unsigned short melee_state, melee_count_a, melee_count_b, melee_scale;
extern short melee_device[2];
extern struct melee_player melee_player[2];
extern struct melee_fleet *melee_fleet[2];
extern unsigned char melee_sprite_sets[12];
extern short melee_sfx_list[5];
extern int melee_frame;
extern char dat_0c1982;
extern int dat_0c1984;
extern char *melee_rosters[2][25];
extern short dat_0f84dc;

void net_link_abort(unsigned char a, unsigned char reason);
void *melee_object_first(void);
void melee_object_free(void *o);
void sprite_sets_free_all(void);
void melee_starfield_free(void);
void melee_swap_player_state(void);
void sprite_sets_preload_list(unsigned char *list, int n);
void melee_rescale_sprite_set(unsigned char set, unsigned short scale);
void sfx_prepare_list(short *list, int n);
void sub_0508a0(int a);
void sub_050770(void);
void net_send_ready(void);
void net_exchange_player_device(int a, int b);
void melee_redraw_scene(void);
void net_melee_process_packets(void);
void melee_collision_pass(void);
void melee_update_world(void);
char melee_frame_step(short a);
void melee_force_frame_if_needed(void);
short melee_poll_player_input(int *input);
void sfx_stop(short n);
void net_send_abort(void);
char interface_is_running(void);
void melee_end(unsigned char reason);
void melee_ship_select_screen(short *a, short *b, unsigned char c);
void key_flush(void);

void game_frame_update(int *input)
{
    unsigned i;
    void *o;
    short key;
    short sel;
    int j;
    short sel2;

    key = 0;
    if (melee_state == 1) {
        for (i = 0; i < 12; i++) {
            sprite_sets_preload_list(&melee_sprite_sets[i], 1);
            if (melee_scale != 100
                && (melee_sprite_sets[i] == (unsigned char)3 || melee_sprite_sets[i] == (unsigned char)4
                    || melee_sprite_sets[i] == (unsigned char)5))
                melee_rescale_sprite_set(melee_sprite_sets[i], melee_scale);
        }
    }
    if (!melee_paused)
        sfx_prepare_list(melee_sfx_list, 5);
    if (melee_state == 1 || melee_paused) {
        dat_0c1984 = 0;
        dat_0c1982 = 0;
        melee_frame = 0;
        for (j = 0; j < melee_count_a; j++)
            sub_0508a0(0);
        for (j = 0; j < melee_count_b; j++)
            sub_050770();
        melee_state = 2;
    } else if (link_active && melee_state && melee_device[0] != -1 && melee_device[1] != -1) {
        net_send_ready();
        net_exchange_player_device(1, 1);
    }
    if (melee_paused) {
        melee_paused = 0;
        melee_redraw_scene();
    }
    melee_abort = 0;
    melee_quit = 0;
    while (melee_player[0].active && melee_player[1].active && !melee_abort) {
        dat_0c1205 = melee_abort;
        net_melee_process_packets();
        melee_collision_pass();
        net_melee_process_packets();
        if (melee_abort)
            continue;
        melee_update_world();
        net_melee_process_packets();
        if (melee_abort)
            continue;
        if ((!link_active || link_kind == (char)3) && !melee_lockstep_off || melee_frame % 2 == 0)
            if (melee_frame_step(0))
                melee_force_frame_if_needed();
        net_melee_process_packets();
        if ((!link_active || link_kind == (char)3) && !melee_lockstep_off || melee_frame++ % 2) {
            key = melee_poll_player_input(input);
            if (key == 0x400 || melee_paused) {
                melee_quit = 0;
                break;
            }
        }
        if (melee_quit && melee_frame % 2 == 0)
            break;
    }
    sfx_stop(-1);
    if (melee_quit && link_active)
        net_send_abort();
    melee_abort = 0;
    if (interface_is_running() && !melee_player[0].f8)
        melee_player[0].active = 0;
    if (melee_paused || !melee_player[0].active || !melee_player[1].active) {
        if (!melee_paused) {
            sel = 0x1E;
            if (link_active && dat_0c28bc)
                melee_swap_player_state();
            dat_0c282e = 0;
            melee_state = 0;
            if (interface_is_running()) {
                for (i = 0; i < 2; i++)
                    if (melee_player[i].active)
                        melee_rosters[i][melee_device[i]][1] = melee_fleet[i]->count;
            }
            melee_ship_select_screen(&sel, &sel2, melee_player[0].active == 0);
            melee_starfield_free();
            sprite_sets_free_all();
            melee_device[1] = -1;
            melee_device[0] = -1;
        }
        while ((o = melee_object_first()) != 0)
            melee_object_free(o);
    } else if (key == 0x400) {
        melee_redraw_scene();
        melee_end((dat_0f84dc & (short)0x400) == 0);
    } else {
        if (link_active && dat_0c28bc)
            melee_swap_player_state();
        key_flush();
    }
}
