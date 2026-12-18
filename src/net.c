/* Network link of HyperMelee, SC3.EXE 0x41FD0-0x4216F: a random number that is the same on
   both sides of a link (only the local side draws), swapping the two players (the local one is
   player 1). The seed exchange net_sync_control_state is a draft in wip/netwip.c. */
#include <string.h>

#pragma pack(1)
struct packet {                     /* 64 bytes */
    char tag[12];
    int v;                          /* +0x0C */
    char rest[48];
};

struct player_input {               /* 5 bytes */
    void *button_state;
    unsigned char kind;
};

struct melee_player {
    char b[0x38];
};

struct mship {
    char pad[0x3F];
    short (*control)(void);         /* +0x3F */
};
#pragma pack()

extern short link_active, dat_0c28bc, dat_0f84da;
extern char link_kind, dat_0c282e, net_pending, melee_paused;
extern int serial_port, net_desync_count, rng_seed;
extern struct packet pkt_quit, pkt_rand, pkt_plyr, pkt_ropn, pkt_sync;
extern struct player_input player_input[2];
extern struct melee_player melee_player[2];
extern char melee_names[2][50];
extern unsigned short melee_score[4];
extern struct mship *melee_fleet[2];
extern char dat_0a970c[], dat_0a9728[], dat_0a973c[];

int sub_06171c(void);
void sub_061740(int seed);
void ipx_send_datagram(struct packet p);
void ipx_exchange_frames(void);
char *ipx_dequeue_packet(void);
char net_abort_key_pressed(void);
short net_recv_msg(void);
short net_send_msg(int b);
void serial_putc(int port, unsigned char c);
int serial_getc_nowait(int port);
void melee_message_banner(int kind, char *s);
short net_ipx_session_open(void);
int net_ipx_session_close(void);
short net_serial_connect(void);
int net_link_close(unsigned char a);
void delay_ticks(int n);
short net_melee_frame_sync(void);

int melee_rand(char local)
{
    if (!link_active || local)
        return sub_06171c();
    return 0;
}

void net_nop(void)
{
}

void melee_swap_player_state(void)
{
    struct melee_player mp;
    char names[50];
    struct player_input pi;
    unsigned short s2, s0;

    memcpy(&pi, &player_input[0], sizeof(pi));
    memcpy(&mp, &melee_player[0], sizeof(mp));
    memcpy(names, melee_names[0], 50);
    s0 = melee_score[0];
    s2 = melee_score[2];
    memcpy(&player_input[0], &player_input[1], sizeof(pi));
    memcpy(&melee_player[0], &melee_player[1], sizeof(mp));
    memcpy(melee_names[0], melee_names[1], 50);
    melee_score[0] = melee_score[1];
    melee_score[2] = melee_score[3];
    memcpy(&player_input[1], &pi, sizeof(pi));
    memcpy(&melee_player[1], &mp, sizeof(mp));
    memcpy(melee_names[1], names, 50);
    melee_score[3] = s2;
    melee_score[1] = s0;
    dat_0c28bc = !dat_0c28bc;
}
