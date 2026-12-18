/* Network link, draft: net_sync_control_state (SC3.EXE 0x42170-0x4239F), the random seed
   sent over IPX in a packet or over a modem/cable as 7 bytes of 5 bits. */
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
unsigned char serial_getc_nowait(int port);
void melee_message_banner(int kind, char *s);
short net_ipx_session_open(void);
int net_ipx_session_close(void);
short net_serial_connect(void);
int net_link_close(unsigned char a);
void delay_ticks(int n);
short net_melee_frame_sync(void);

char net_sync_control_state(char master)
{
    char *p;
    int s, c;
    unsigned short i;

    switch (link_kind) {
    case 3:
        if (master) {
            pkt_rand.v = rng_seed;
            ipx_send_datagram(pkt_rand);
            break;
        }
        ipx_exchange_frames();
        for (;;) {
            if (!net_abort_key_pressed())
                return 0;
            p = ipx_dequeue_packet();
            if (!p)
                continue;
            if (!net_abort_key_pressed())
                return 0;
            if (!memcmp(p, &pkt_rand, 8)) {
                rng_seed = ((struct packet *)p)->v;
                sub_061740(rng_seed);
                return 1;
            }
            if (!memcmp(p, &pkt_quit, 8)) {
                sub_061740(rng_seed);
                return 1;
            }
        }
    case 1:
    case 2:
        if (master) {
            s = rng_seed;
            serial_putc(serial_port, 0xC3);
            for (i = 0; i < 7; i++) {
                if (!net_abort_key_pressed())
                    return 0;
                c = s & 0xF8000000;
                if (i == 6)
                    c = (unsigned)c >> 30;
                else
                    c = (unsigned)c >> 27;
                c++;
                s <<= 5;
                serial_putc(serial_port, c);
            }
            sub_061740(rng_seed);
            return 1;
        }
        for (;;) {
            if (!net_abort_key_pressed())
                return 0;
            c = (unsigned char)serial_getc_nowait(serial_port);
            if (c == 0xC3)
                break;
            if (c == 0xC0)
                return 0;
            if (c == 0xC6)
                return 0;
            if (c == 0xC1)
                return 0;
        }
        i = 0;
        s = 0;
        for (;;) {
            if (!net_abort_key_pressed())
                return 0;
            c = serial_getc_nowait(serial_port);
            if (!(char)c)
                continue;
            c &= 0xFF;
            if (c == 0xC0)
                return 0;
            if (c == 0xC1)
                return 0;
            if (c == 0xC6)
                return 0;
            s |= c - 1 & 0x3F;
            i++;
            if (i >= 7)
                break;
            if (i == 6)
                s <<= 2;
            else
                s <<= 5;
        }
        rng_seed = s;
        break;
    default:
        return 1;
    }
    sub_061740(rng_seed);
    return 1;
}
