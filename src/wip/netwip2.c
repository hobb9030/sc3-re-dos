/* Network link of HyperMelee, draft: net_melee_frame_sync (SC3.EXE 0x43140-0x437DF), the
   control function of the remote ship - every frame both sides exchange their buttons and a
   checksum of the battle (the sum of the velocities of all objects). IPX: "SC3KEY" packets
   (keys, checksum); on a mismatch both sides count their objects ("SC3INFO", with the view)
   and send every object ("SC3ELEM": name, old position, velocity) - a debugging aid that only
   waits until the other side has sent as many - then the battle is paused. Modem/cable: the
   keys as 0x40|keys, then a 6-bit checksum (never 0) as 0x40|sum; 0x80|x echoes, 0xC0 pause,
   0xC1 quit, 0xC6 resync. After three mismatches both ships are destroyed and the link
   resyncs. The logic is complete; registers differ (73 lines, see the report).
   The function after it (0x437E0-0x439EF) is in netfleet.c. */
#include <string.h>

#pragma pack(1)
struct key {
    short keys;
    int sum;                        /* +0x02 */
};

struct packet {                     /* 64 bytes */
    char tag[12];
    union {
        int v;
        short w;
        unsigned char b[52];
        struct key key;
        struct {
            short count;
            short x, y, range, view3d, f197a, zoom;
        } info;
        struct {
            char name[32];
            int oldx, oldy;         /* +0x2C */
            int vx, vy;             /* +0x34 */
        } elem;
    } u;                            /* +0x0C */
};

struct mpos {
    int x, y;
};

struct mvec {
    unsigned char angle;
    int x, y;
};

struct mobj {
    char *name;
    struct mobj *prev;              /* +0x04 */
    struct mobj *next;              /* +0x08 */
    char padc[0x1A];
    struct mvec vel;                /* +0x26 */
    struct mpos old;                /* +0x2F */
};
#pragma pack()

extern char link_kind, melee_paused, net_serial_peek;
extern int serial_port;
extern unsigned net_desync_count;
extern short melee_keys;
extern short dat_0c1988, dat_0c198a, dat_0c198c, dat_0c197c, dat_0c197a, dat_0c197e;
extern struct packet pkt_quit, pkt_wait;
extern struct packet pkt_key, pkt_info, pkt_elem;    /* SC3KEY, SC3INFO, SC3ELEM */

int ipx_send_datagram(struct packet p);
void ipx_exchange_frames(void);
char *ipx_dequeue_packet(void);
void serial_putc(int port, unsigned char c);
unsigned char serial_getc_nowait(int port);
unsigned get_ticks(void);
struct mobj *melee_object_first(void);
void melee_show_paused(void);
void melee_redraw_scene(void);
char melee_frame_step(short n);
char *sub_0707fa(char *dst, char *src, unsigned n);
short net_wait_ready(char master);
char net_exchange_player_device(char send_first, char one_way);
char net_resync_handshake(void);
void melee_kill_both(void);
char net_abort_key_pressed(void);

short net_melee_frame_sync(void)
{
    struct packet *p, *q;
    struct key *kp;
    struct mobj *o;
    int ack;
    short r, n;
    int done, sum, x, got;
    unsigned deadline;
    unsigned char c;
    unsigned t;
    unsigned char chk;
    short k;

    switch (link_kind) {
    case 3:
        p = (struct packet *)ipx_dequeue_packet();
        if (p && !memcmp(p, &pkt_wait, 8)) {
            melee_show_paused();
            if (!net_wait_ready(0))
                return 0x400;
            net_exchange_player_device(0, 1);
            melee_redraw_scene();
            p = 0;
        }
        kp = &pkt_key.u.key;
        kp->keys = melee_keys;
        sum = 0;
        for (o = melee_object_first(); o; o = o ? o->next : 0)
            sum += o->vel.x + o->vel.y;
        kp->sum = sum;
        if (ipx_send_datagram(pkt_key))
            return 0x400;
        t = get_ticks() + 100;
        get_ticks();
        for (;;) {
            if (!p)
                q = (struct packet *)ipx_dequeue_packet();
            else {
                q = p;
                p = 0;
            }
            if (q) {
                if (!memcmp(q, &pkt_key, 8)) {
                    kp = &q->u.key;
                    r = kp->keys;
                    if (kp->sum == sum)
                        break;
                    if (++net_desync_count > 3) {
                        net_desync_count = 0;
                        melee_kill_both();
                    }
                    net_resync_handshake();
                    n = 0;
                    for (o = melee_object_first(); o; o = o ? o->next : 0) {
                        if (!net_abort_key_pressed())
                            return 0x400;
                        n++;
                    }
                    pkt_info.u.info.x = dat_0c1988;
                    pkt_info.u.info.y = dat_0c198a;
                    pkt_info.u.info.range = dat_0c198c;
                    pkt_info.u.info.count = n;
                    pkt_info.u.info.view3d = dat_0c197c;
                    pkt_info.u.info.f197a = dat_0c197a;
                    pkt_info.u.info.zoom = dat_0c197e;
                    k = 1;
                    ipx_send_datagram(pkt_info);
                    o = melee_object_first();
                    deadline = get_ticks() + 50;
                    while (o || k) {
                        if (!net_abort_key_pressed())
                            return 0x400;
                        while ((q = (struct packet *)ipx_dequeue_packet()) != 0) {
                            if (!net_abort_key_pressed())
                                return 0x400;
                            if (!memcmp(q, &pkt_quit, 8))
                                return 0x400;
                            if (!memcmp(q, &pkt_info, 8))
                                k = q->u.w;
                            else if (!memcmp(q, &pkt_elem, 8))
                                k--;
                        }
                        if (o && get_ticks() >= deadline) {
                            sub_0707fa(pkt_elem.u.elem.name, o->name, 0x1F);
                            pkt_elem.u.elem.name[0x1F] = 0;
                            pkt_elem.u.elem.oldx = o->old.x;
                            pkt_elem.u.elem.oldy = o->old.y;
                            pkt_elem.u.elem.vx = o->vel.x;
                            pkt_elem.u.elem.vy = o->vel.y;
                            ipx_send_datagram(pkt_elem);
                            o = o ? o->next : 0;
                            deadline = get_ticks() + 50;
                        }
                    }
                    melee_paused = 1;
                    r = 0x400;
                    break;
                }
                if (!memcmp(q, &pkt_wait, 8)) {
                    melee_show_paused();
                    if (!net_wait_ready(0))
                        return 0x400;
                    net_exchange_player_device(0, 1);
                } else if (!memcmp(q, &pkt_quit, 8))
                    return 0x400;
            }
            if (get_ticks() >= t) {
                ipx_exchange_frames();
                t = get_ticks() + 1000;
            }
        }
        break;
    case 1:
    case 2:
        c = serial_getc_nowait(serial_port);
        net_serial_peek = c;
        if (c == 0xC0) {
            melee_show_paused();
            if (!net_wait_ready(0))
                return 0x400;
            net_exchange_player_device(0, 1);
            net_serial_peek = 0;
            melee_redraw_scene();
        }
        sum = 0;
        for (o = melee_object_first(); o; o = o ? o->next : 0)
            sum += o->vel.x + o->vel.y;
        serial_putc(serial_port, melee_keys & 0x3F | 0x40);
        x = sum / 256;
        sum += x;
        x /= 256;
        sum += x;
        ack = 1;                    /* the echo of the keys is not awaited (as in the original) */
        r = 0x400;
        got = 0;
        chk = (x / 256 + sum) & 0x3F;
        if (!chk)
            chk = 1;
        serial_putc(serial_port, chk | 0x40);
        melee_frame_step(1);
        while (!ack || !got) {
            if (!net_serial_peek)
                c = serial_getc_nowait(serial_port);
            else {
                c = net_serial_peek;
                net_serial_peek = 0;
            }
            if (!c)
                continue;
            switch (c & 0xC0) {
            case 0x40:
                got = 1;
                r = c & 0x3F;
                break;
            case 0x80:
                if ((c & 0x3F) == melee_keys)
                    ack = 1;
                break;
            case 0xC0:
                if (c == 0xC0) {
                    melee_show_paused();
                    if (!net_wait_ready(0))
                        return 0x400;
                    net_exchange_player_device(0, 1);
                }
                if ((c & 0x3F) == 1)
                    return 0x400;
                if ((c & 0x3F) == 6) {
                    melee_paused = 1;
                    r = 0x400;
                    got = 1;
                }
                break;
            }
        }
        c = 0;
        if (got) {
            if (!melee_paused) {
                done = 0;
                do {
                    c = serial_getc_nowait(serial_port);
                    if (c) {
                        if ((c & 0xC0) != 0x40) {
                            if ((c & 0x3F) == 1)
                                return 0x400;
                            if ((c & 0x3F) == 6) {
                                r = 0x400;
                                melee_paused = 1;
                            }
                        }
                        done = 1;
                        c &= 0x3F;
                    }
                } while (!done);
            }
            if (c != chk || melee_paused) {
                if (++net_desync_count > 3) {
                    net_desync_count = 0;
                    melee_kill_both();
                }
                net_resync_handshake();
                melee_paused = 1;
                r = 0x400;
            }
        }
        break;
    }
    return r;
}
