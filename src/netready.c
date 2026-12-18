/* Network link of HyperMelee, SC3.EXE 0x42EB0-0x4313D: sending the fleet order of a player,
   "abort", "ready" and waiting for it, damaging both ships. */
#include <string.h>

#pragma pack(1)
struct packet {                     /* 64 bytes */
    char tag[12];
    union {
        int v;
        short w;
        unsigned char b[52];
    } u;                            /* +0x0C */
};
#pragma pack()

extern char link_kind, net_pending;
extern int serial_port;
extern struct packet pkt_quit, pkt_ship, pkt_wait, pkt_ret, pkt_flet, pkt_ordr;
extern short net_fleet_counts[28], net_fleet_list[25];

void ipx_send_datagram(struct packet p);
void ipx_exchange_frames(void);
char *ipx_dequeue_packet(void);
char net_abort_key_pressed(void);
void serial_putc(int port, unsigned char c);
unsigned char serial_getc_nowait(int port);
void melee_get_player_ships(void **a, void **b);
void entity_take_damage(void *e, char n);
short net_recv_msg(void);
short net_send_msg(unsigned short v);

int net_send_fleet_list(unsigned short *list)
{
    unsigned short i;

    net_pending = 0;
    switch (link_kind) {
    case 3:
        memcpy(pkt_ordr.u.b, list, 0x32);
        ipx_send_datagram(pkt_ordr);
        break;
    case 1:
    case 2:
        for (i = 0; i < 25; i++)
            if (net_send_msg(list[i] + 1) <= 0)
                return 0;
        break;
    }
    return 1;
}

void net_send_abort(void)
{
    switch (link_kind) {
    case 3:
        ipx_send_datagram(pkt_wait);
        break;
    case 1:
    case 2:
        serial_putc(serial_port, 0xC0);
        break;
    }
}

void net_send_ready(void)
{
    switch (link_kind) {
    case 3:
        ipx_send_datagram(pkt_ret);
        break;
    case 1:
    case 2:
        serial_putc(serial_port, 0xC2);
        break;
    }
}

short net_wait_ready(char master)
{
    char *p;
    int c;

    switch (link_kind) {
    case 3:
        ipx_exchange_frames();
        for (;;) {
            if (!net_abort_key_pressed())
                return master ? 1 : 0;
            p = ipx_dequeue_packet();
            if (p) {
                if (!net_abort_key_pressed())
                    return master ? 1 : 0;
                if (!memcmp(p, &pkt_ret, 8))
                    return 1;
                if (!memcmp(p, &pkt_quit, 8))
                    return 0;
            }
            if (master)
                return 1;
        }
    case 1:
    case 2:
        for (;;) {
            if (!net_abort_key_pressed())
                return 0;
            c = (unsigned char)serial_getc_nowait(serial_port);
            if (c == 0xC2)
                return 1;
            if (c == 0xC0)
                return 0;
            if (c == 0xC1)
                return 0;
            if (master)
                return 1;
        }
    }
    return 1;
}

void melee_kill_both(void)
{
    void *a, *b;

    melee_get_player_ships(&a, &b);
    if (a)
        entity_take_damage(a, 0x2A);
    if (b)
        entity_take_damage(b, 0x2A);
}
