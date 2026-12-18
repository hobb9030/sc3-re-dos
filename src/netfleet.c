/* Network link of HyperMelee, SC3.EXE 0x437E0-0x439EF: "quit", Esc while waiting for the
   other side (it also ends a running battle), clearing the fleet of a player, and exchanging
   the fleets (the counts per ship class and the order) - the side whose turn it is sends, the
   other receives. The two static helpers are tail-called by net_exchange_fleet, so wcc386
   places their entries after it, and the body of net_recv_fleet stays after
   melee_reset_player_fleet (0x438E6), as in the original. */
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

struct melee_player {               /* 0x38 bytes: [0] the count, then per ship class */
    short w[28];
};
#pragma pack()

extern char link_kind, melee_quit;
extern int serial_port;
extern unsigned short melee_state;
extern short dat_0f84da;
extern struct packet pkt_quit;
extern struct melee_player melee_player[2];
extern char melee_names[2][50];
extern unsigned short melee_score[4];

void ipx_send_datagram(struct packet p);
void serial_putc(int port, unsigned char c);
int key_pressed(void);
int key_get(void);
void key_flush(void);
short net_send_fleet_counts(short *c);
short net_send_fleet_list(char *list);
short *net_recv_fleet_counts(void);
short *net_recv_fleet_list(void);

void net_send_quit(void)
{
    switch (link_kind) {
    case 3:
        ipx_send_datagram(pkt_quit);
        break;
    case 1:
    case 2:
        serial_putc(serial_port, 0xC1);
        break;
    }
}

char net_abort_key_pressed(void)
{
    if (key_pressed() && key_get() == 0x1B) {
        key_flush();
        if (melee_state == 2)
            melee_quit = 1;
        return 0;
    }
    return 1;
}

void melee_reset_player_fleet(unsigned short p)
{
    unsigned short i;

    for (i = 0; i < 25; i++)
        ((short *)melee_names[p])[i] = -1;
    for (i = 0; i < 27; i++)
        melee_player[p].w[i + 1] = 0;
    melee_player[p].w[0] = 0;
    melee_score[p] = 0;
}

static short net_recv_fleet(unsigned short p)
{
    short *c;
    short *l;

    melee_reset_player_fleet(p);
    c = net_recv_fleet_counts();
    if (!c)
        return 0;
    memcpy(&melee_player[p], c, 0x34);
    l = net_recv_fleet_list();
    if (!l)
        return 0;
    memcpy(melee_names[p], l, 0x32);
    return 1;
}

static short net_send_fleet(unsigned short p)
{
    if (!net_send_fleet_counts(melee_player[p].w))
        return 0;
    if (!net_send_fleet_list(melee_names[p]))
        return 0;
    return 1;
}

short net_exchange_fleet(unsigned short p)
{
    if (dat_0f84da) {
        if (p)
            return net_recv_fleet(p);
        return net_send_fleet(p);
    }
    if (p)
        return net_send_fleet(p);
    return net_recv_fleet(p);
}
