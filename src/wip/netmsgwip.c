/* Network link, drafts: receiving the fleet counts and the fleet order of a player (the
   original shares one `return 0` block between the IPX and the serial paths). */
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

short *net_recv_fleet_counts(void)
{
    char *p;
    unsigned short i;

    net_pending = 0;
    switch (link_kind) {
    case 3:
        ipx_exchange_frames();
        for (;;) {
            if (!net_abort_key_pressed())
                break;
            p = ipx_dequeue_packet();
            if (!p)
                continue;
            if (!net_abort_key_pressed())
                break;
            if (!memcmp(p, &pkt_flet, 8))
                return (short *)(p + 0xC);
            if (!memcmp(p, &pkt_wait, 8))
                break;
            if (!memcmp(p, &pkt_quit, 8))
                break;
            if (!memcmp(p, &pkt_ret, 8))
                break;
        }
        break;
    case 1:
    case 2:
        for (i = 0; i < 27; i++)
            net_fleet_counts[i + 1] = 0;
        net_fleet_counts[0] = 0;
        net_fleet_counts[0] = net_recv_msg();
        if (net_fleet_counts[0] < 0)
            return 0;
        for (i = 0; i < 25; i++) {
            net_fleet_counts[i + 1] = net_recv_msg();
            if (net_fleet_counts[i + 1] < 0)
                return 0;
        }
        return net_fleet_counts;
    }
    return 0;
}

short *net_recv_fleet_list(void)
{
    char *p;
    unsigned short i;

    net_pending = 0;
    switch (link_kind) {
    case 3:
        ipx_exchange_frames();
        for (;;) {
            if (!net_abort_key_pressed())
                break;
            p = ipx_dequeue_packet();
            if (!p)
                continue;
            if (!net_abort_key_pressed())
                break;
            if (!memcmp(p, &pkt_ordr, 8))
                return (short *)(p + 0xC);
            if (!memcmp(p, &pkt_wait, 8))
                break;
            if (!memcmp(p, &pkt_quit, 8))
                break;
            if (!memcmp(p, &pkt_ret, 8))
                break;
        }
        break;
    case 1:
    case 2:
        for (i = 0; i < 25; i++)
            net_fleet_list[i] = -1;
        for (i = 0; i < 25; i++) {
            net_fleet_list[i] = net_recv_msg();
            if (net_fleet_list[i] < 0)
                return 0;
            net_fleet_list[i]--;
        }
        return net_fleet_list;
    }
    return 0;
}
