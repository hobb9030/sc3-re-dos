/* The battle, SC3.EXE 0x2EA30-0x2EA9F (start of the module of the main loop and the menus):
   ending a battle. The frame loop game_frame_update is a draft in wip/meleewip.c. */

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
void melee_ship_select_screen(short *a, short *b, unsigned char c);
void key_flush(void);

void melee_end(unsigned char reason)
{
    void *o;

    if (link_active)
        net_link_abort(0, reason);
    melee_state = 0;
    while ((o = melee_object_first()) != 0)
        melee_object_free(o);
    sprite_sets_free_all();
    melee_starfield_free();
    if (link_active && dat_0c28bc)
        melee_swap_player_state();
    melee_device[1] = -1;
    melee_device[0] = -1;
}
