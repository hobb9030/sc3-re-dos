/* Network link of HyperMelee, SC3.EXE 0x423A0-0x42972: handshakes over IPX (64-byte packets
   with an 8-byte tag, passed by value) or a modem/cable (single bytes): the input device of
   each side, "ready", resync, opening and closing the link. */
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

char net_sync_control_state(char master);
void melee_swap_player_state(void);

char net_recv_player_device(void)
{
    char *p;
    int v;
    short r;

    net_pending = 0;
    switch (link_kind) {
    case 3:
        ipx_exchange_frames();
        for (;;) {
            if (!net_abort_key_pressed())
                return 0;
            p = ipx_dequeue_packet();
            if (!p)
                continue;
            if (!net_abort_key_pressed())
                return 0;
            if (!memcmp(p, &pkt_plyr, 8)) {
                v = p[0xC];
                goto got;
            }
            if (!memcmp(p, &pkt_quit, 8))
                goto done;
        }
    case 1:
    case 2:
        r = net_recv_msg();
        if (r < 0)
            return 0;
        v = r;
        if (v == 0xC6) {
            melee_paused = 1;
            return 0;
        }
        break;
    default:
    done:
        return 1;
    }
got:
    dat_0c282e = v >= 5;
    return 1;
}

char net_send_player_device(void)
{
    unsigned short i;

    net_pending = 0;
    switch (link_kind) {
    case 3:
        i = melee_fleet[0]->control == net_melee_frame_sync ? 1 : 0;
        pkt_plyr.v = player_input[i].kind;
        ipx_send_datagram(pkt_plyr);
        break;
    case 1:
    case 2:
        i = melee_fleet[0]->control == net_melee_frame_sync ? 1 : 0;
        if (net_send_msg(player_input[i].kind) <= 0)
            return 0;
        break;
    }
    return 1;
}

char net_exchange_player_device(char send_first, char one_way)
{
    if (send_first) {
        if (!net_send_player_device())
            return 0;
        if (one_way)
            return 1;
        if (!net_recv_player_device())
            return 0;
    } else {
        if (!net_recv_player_device())
            return 0;
        if (one_way)
            return 1;
        if (!net_send_player_device())
            return 0;
    }
    return 1;
}

char net_wait_msg5(void)
{
    char *p;

    net_pending = 0;
    switch (link_kind) {
    case 3:
        ipx_exchange_frames();
        for (;;) {
            if (!net_abort_key_pressed())
                return 0;
            p = ipx_dequeue_packet();
            if (!p)
                continue;
            if (!net_abort_key_pressed())
                return 0;
            if (!memcmp(p, &pkt_ropn, 8))
                return 1;
            if (!memcmp(p, &pkt_quit, 8))
                return 0;
        }
    case 1:
    case 2:
        if (net_recv_msg() != 5)
            return 0;
        break;
    }
    return 1;
}

char net_send_msg5(void)
{
    net_pending = 0;
    switch (link_kind) {
    case 3:
        ipx_send_datagram(pkt_ropn);
        break;
    case 1:
    case 2:
        if (net_send_msg(5) <= 0)
            return 0;
        break;
    }
    return 1;
}

char net_melee_ready_handshake(char first)
{
    melee_message_banner(1, dat_0a970c);
    if (first) {
        if (!net_send_msg5())
            return 0;
        if (!net_wait_msg5())
            return 0;
    } else {
        if (!net_wait_msg5())
            return 0;
        if (!net_send_msg5())
            return 0;
    }
    if (!net_sync_control_state(link_kind == (char)3 ? dat_0f84da == 0 : (unsigned short)dat_0f84da))
        return 0;
    if (!net_exchange_player_device(link_kind == (char)3 ? dat_0f84da == 0 : (unsigned short)dat_0f84da, 0))
        return 0;
    if (link_active && !dat_0c28bc && player_input[dat_0f84da != 0].kind != (unsigned char)4)
        melee_swap_player_state();
    return 1;
}

char net_wait_peer_resync(void)
{
    char *p;
    short r;

    net_pending = 0;
    switch (link_kind) {
    case 3:
        ipx_exchange_frames();
        for (;;) {
            if (!net_abort_key_pressed())
                return 1;
            p = ipx_dequeue_packet();
            if (!p)
                continue;
            if (!net_abort_key_pressed())
                return 1;
            if (!memcmp(p, &pkt_sync, 8))
                return 1;
            if (!memcmp(p, &pkt_quit, 8)) {
            fail:
                return 0;
            }
        }
    case 1:
    case 2:
        r = net_recv_msg();
        if (r == 0xC6)
            return 1;
        if (r >= 0)
            goto fail;
        break;
    }
    return 1;
}

char net_send_resync(void)
{
    net_pending = 0;
    switch (link_kind) {
    case 3:
        ipx_send_datagram(pkt_sync);
        break;
    case 1:
    case 2:
        net_send_msg(0xC6);
        break;
    }
    return 1;
}

char net_resync_handshake(void)
{
    do
        net_send_resync();
    while (!net_wait_peer_resync());
    return 1;
}

int net_link_open(void)
{
    net_desync_count = 0;
    switch (link_kind) {
    case 3:
        melee_message_banner(1, dat_0a9728);
        link_active = net_ipx_session_open();
        break;
    case 1:
    case 2:
        link_active = net_serial_connect();
        break;
    }
    if (link_active && !dat_0c28bc && player_input[dat_0f84da != 0].kind != (unsigned char)4)
        melee_swap_player_state();
    return (unsigned short)link_active;
}

int net_link_abort(unsigned char a, char show)
{
    int r;

    r = 0;
    if (show) {
        melee_message_banner(4, dat_0a973c);
        delay_ticks(2500);
    }
    switch (link_kind) {
    case 3:
        ipx_send_datagram(pkt_quit);
        ipx_exchange_frames();
        r = net_ipx_session_close();
        break;
    case 1:
    case 2:
        serial_putc(serial_port, 0xC1);
        r = net_link_close(a);
        break;
    }
    if (link_active && dat_0c28bc)
        melee_swap_player_state();
    link_active = 0;
    dat_0c282e = 0;
    return r;
}
