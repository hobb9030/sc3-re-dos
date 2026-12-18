/* Network link of HyperMelee, SC3.EXE 0x42CD0-0x42D7F: sending the fleet counts of a player. */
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

int net_send_fleet_counts(unsigned short *c)
{
    unsigned short i;

    net_pending = 0;
    switch (link_kind) {
    case 3:
        memcpy(pkt_flet.u.b, c, 0x34);
        ipx_send_datagram(pkt_flet);
        break;
    case 1:
    case 2:
        if (net_send_msg(c[0]) <= 0)
            return 0;
        for (i = 0; i < 25; i++)
            if (net_send_msg(c[i + 1]) <= 0)
                return 0;
        break;
    }
    return 1;
}
