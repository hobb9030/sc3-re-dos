/* Network link of HyperMelee, SC3.EXE 0x42980-0x42B8F: one message - a short in an IPX
   packet, or a byte with bit 6 set over a modem/cable, echoed with bit 7 when the sender waits
   for it. */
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

short net_recv_msg(void)
{
    char *p;
    unsigned char c;

    switch (link_kind) {
    case 3:
        ipx_exchange_frames();
        for (;;) {
            if (!net_abort_key_pressed())
                return -1;
            p = ipx_dequeue_packet();
            if (!p)
                continue;
            if (!net_abort_key_pressed())
                return -1;
            if (!memcmp(p, &pkt_ship, 8))
                return ((struct packet *)p)->u.w;
            if (!memcmp(p, &pkt_wait, 8))
                return -1;
            if (!memcmp(p, &pkt_quit, 8))
                return -1;
            if (!memcmp(p, &pkt_ret, 8))
                return -1;
        }
    case 1:
    case 2:
        for (;;) {
            if (!net_abort_key_pressed())
                return -1;
            c = serial_getc_nowait(serial_port);
            if (!c)
                continue;
            if (c == 0xC0)
                return -1;
            if (c == 0xC6) {
                if (net_pending)
                    serial_putc(serial_port, c | 0x80);
                return c;
            }
            if (!(c & 0x40))
                continue;
            c &= 0x3F;
            if (net_pending)
                serial_putc(serial_port, c | 0x80);
            return c;
        }
    }
    return -1;
}

short net_send_msg(unsigned short v)
{
    unsigned char c;

    switch (link_kind) {
    case 3:
        pkt_ship.u.w = v;
        ipx_send_datagram(pkt_ship);
        break;
    case 1:
    case 2:
        serial_putc(serial_port, (unsigned char)v | 0x40);
        if (net_pending) {
            for (;;) {
                c = serial_getc_nowait(serial_port);
                if (!net_abort_key_pressed())
                    return -1;
                if (!c)
                    continue;
                if (c == 0xC0)
                    continue;
                if (!(c & 0x80))
                    continue;
                if ((c & 0x3F) == v)
                    break;
            }
        }
        break;
    }
    return 1;
}
