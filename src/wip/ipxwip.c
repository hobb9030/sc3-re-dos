/* IPX, drafts: ipx_listen (0x43DE0), ipx_exchange_frames (0x44220), net_melee_process_packets
   (0x44490), net_ipx_handshake (0x446E0).
   net_ipx_handshake: declarations `unsigned last, now; unsigned short i, tries; struct ecb *e;`
   with `e = &ipx_rx_ecb[i]` give the original esi pointer (permute.py), but only together with
   `if (!(int)dat_0f84da)` (which adds a cwde) - each alone stays at 3-4 lines. Tried local copies
   of the flag (short/char/int), other test forms - no full match. ipx_exchange_frames: register
   choices (esi/edi, ecx/esi), permute.py 10 rounds - no gain.
   Tried (rewrite round, 24.11): net_ipx_handshake now uses `e = &ipx_rx_ecb[i]` (4 -> 3
   lines; left: imul/load of the ecb pointer in esi/eax swapped); all 120 declaration orders,
   `i + ipx_rx_ecb`, `e = ipx_rx_ecb; e += i`, char-pointer casts, nested if instead of
   continue, `== 0` / `!(short)` / `!(unsigned short)` / assignment-in-if / `!memcmp` forms of
   the dat_0f84da test, permute.py 8 rounds - no gain. ipx_exchange_frames: declaration orders,
   `tries++` split, `goto` instead of break, short tries, permute.py 8 rounds - no gain.
   ipx_listen matched (wave 3, 24.11): the ECB address for r.es/r.esi goes through the same
   local `a` as the two fragment addresses (`a = (unsigned)&ipx_rx_ecb[i];`).
   Tried (wave 4, 24.11): net_ipx_handshake without `e` (ipx_rx_ecb[i] twice: 4 lines);
   ipx_exchange_frames: int deadline, a `p` local for the packet, `i = 0;` before the for,
   do/while for the outer loop, `ipx_acked++` - no gain (the constant 1 and the tries++ temp
   take ecx/esi instead of esi/edi).
   Tried (near round, 24.11): net_ipx_handshake with an int index local, an offset local,
   `&ipx_rx_ecb[(int)i]`, `e = ipx_rx_ecb; e += i`/`e = &e[i]`, a `base` pointer local (4 lines:
   ptr in esi but the sum goes to eax; all 720 split declaration orders: 3 at best) - no gain.
   ipx_exchange_frames: listen before `ipx_acked = 1`, `(unsigned short)1`, tries++ split or
   `tries = tries + 1`, split declaration orders (24) - no gain (6 lines). */
#include <string.h>

#pragma pack(1)
struct rmregs {                     /* DPMI real-mode call structure, 0x32 bytes */
    unsigned edi, esi, ebp, res, ebx, edx, ecx, eax;
    unsigned short flags, es, ds, fs, gs, ip, cs, sp, ss;
};

struct farptr {                     /* real-mode address */
    unsigned short off, seg;
};

struct ecb {                        /* IPX event control block, 0x30 bytes */
    char *link;
    void *esr;
    char inuse, cc;
    unsigned short socket;
    char ipxws[4];
    char drvws[12];
    char immediate[6];
    unsigned short nfrag;
    struct {
        struct farptr addr;
        unsigned short size;
    } frag[2];
};

struct packet {                     /* 64 bytes, passed by value */
    char tag[8];
    unsigned seq;                   /* +0x08 */
    char data[52];
};

struct rxbuf {
    char **slot;
    unsigned short size;
};
#pragma pack()

extern unsigned short ipx_entry_off, ipx_entry_seg;
extern int ipx_buf_total;
extern char *ipx_buf_block;
extern struct rxbuf ipx_bufs[6];
extern char *ipx_rx_hdr, *ipx_tx_data, *ipx_rx_data, *ipx_tx_hdr;
extern struct ecb *ipx_tx_ecb, *ipx_rx_ecb;
extern struct farptr ipx_far;
extern unsigned short ipx_socket, ipx_last_error;
extern int ipx_error_count;
extern char ipx_peer[0x12];
extern struct packet ipx_tx_pkt, ipx_ack_pkt, ipx_ack_reply, ipx_init_pkt;
extern struct packet ipx_queue[64];
extern unsigned short ipx_q_head, ipx_q_tail, ipx_acked;
extern unsigned ipx_tx_seq, ipx_rx_seq;
extern struct packet ipx_mast_pkt;
extern char ipx_bcast[0x12], ipx_local[0x12];
extern unsigned short dat_0f95ac;
extern short dat_0f84da;
extern char dat_0a9768[];

void dpmi_real_int(int n, struct rmregs *r);
void dpmi_real_call(struct rmregs *r);
char *low_alloc(int size);
int free(void *p);
void ipx_relinquish_control(void);
unsigned get_ticks(void);
int key_last_code(void);
void ipx_exchange_frames(void);
void ipx_listen(int sock);
void ipx_send_packet(char *t, unsigned size, char *data);
void net_melee_process_packets(void);
void melee_message_banner(int kind, char *s);
char net_sync_control_state(char master);
char net_exchange_player_device(char send_first, char one_way);
unsigned short net_swap16(unsigned short v);
void ipx_resolve_target(char *t);
int ipx_send_datagram(struct packet p);
void ipx_reset_rx_queue(void);

void ipx_exchange_frames(void)
{
    unsigned deadline, seq;
    unsigned short tries, i;

    if (ipx_socket == 0 || ipx_acked != 0)
        return;
    tries = 0;
    ipx_ack_pkt.seq = ipx_tx_pkt.seq;
    ipx_send_packet(ipx_peer, 0x40, (char *)&ipx_tx_pkt);
    deadline = get_ticks() + 0x14;
    while (ipx_acked == 0) {
        for (i = 0; i < 8; i++) {
            if (ipx_rx_ecb[i].inuse)
                continue;
            seq = ((struct packet *)(ipx_rx_data + i * 0x222))->seq;
            if (memcmp(ipx_rx_data + i * 0x222, &ipx_ack_pkt, 12) == 0) {
                ipx_acked = 1;
                ipx_listen(ipx_socket);
                break;
            }
            if (memcmp(ipx_rx_data + i * 0x222, &ipx_ack_pkt, 8) == 0
                    || memcmp(ipx_rx_data + i * 0x222, &ipx_init_pkt, 8) == 0
                    || memcmp(ipx_rx_hdr + i * 0x1E + 0x12, ipx_peer, 4) != 0
                    || memcmp(ipx_rx_hdr + i * 0x1E + 0x16, ipx_peer + 4, 6) != 0) {
                ipx_listen(ipx_socket);
            } else {
                if (seq >= ipx_rx_seq) {
                    memcpy(&ipx_queue[ipx_q_tail], ipx_rx_data + i * 0x222, 0x40);
                    if (++ipx_q_tail >= 0x40)
                        ipx_q_tail = 0;
                    ipx_rx_seq = seq + 1;
                }
                ipx_listen(ipx_socket);
                ipx_ack_reply.seq = seq;
                ipx_send_packet(ipx_peer, 0x40, (char *)&ipx_ack_reply);
            }
        }
        ipx_relinquish_control();
        if (key_last_code() == 0x1B)
            return;
        if (get_ticks() >= deadline) {
            if (++tries > 6000)
                return;
            ipx_send_packet(ipx_peer, 0x40, (char *)&ipx_tx_pkt);
            deadline = get_ticks() + 0x14;
        }
    }
}

void net_melee_process_packets(void)
{
    unsigned short i;
    unsigned seq;

    if (ipx_socket == 0)
        return;
    ipx_relinquish_control();
    for (i = 0; i < 8; i++) {
        if (ipx_rx_ecb[i].inuse)
            continue;
        seq = ((struct packet *)(ipx_rx_data + i * 0x222))->seq;
        if (memcmp(ipx_rx_data + i * 0x222, &ipx_ack_pkt, 8) == 0) {
            ipx_listen(ipx_socket);
            if (ipx_acked == 0 && seq == ipx_tx_pkt.seq)
                ipx_acked = 1;
        } else if (memcmp(ipx_rx_data + i * 0x222, &ipx_init_pkt, 8) != 0
                && memcmp(ipx_rx_hdr + i * 0x1E + 0x12, ipx_peer, 4) == 0
                && memcmp(ipx_rx_hdr + i * 0x1E + 0x16, ipx_peer + 4, 6) == 0) {
            if (seq >= ipx_rx_seq) {
                memcpy(&ipx_queue[ipx_q_tail], ipx_rx_data + i * 0x222, 0x40);
                if (++ipx_q_tail >= 0x40)
                    ipx_q_tail = 0;
                ipx_rx_seq = seq + 1;
            }
            ipx_listen(ipx_socket);
            ipx_ack_reply.seq = seq;
            ipx_send_packet(ipx_peer, 0x40, (char *)&ipx_ack_reply);
        } else {
            ipx_listen(ipx_socket);
        }
    }
}

char net_ipx_handshake(void)
{
    unsigned short i, tries;
    unsigned last, now;
    struct ecb *e;

    ipx_reset_rx_queue();
    dat_0f95ac = 0;
    ipx_listen(ipx_socket);
    ipx_send_packet(ipx_bcast, 0x40, (char *)&ipx_init_pkt);
    tries = 0;
    get_ticks();
    for (;;) {
        for (i = 0; i < 8; i++) {
            e = &ipx_rx_ecb[i];
            if (e->inuse)
                continue;
            if (memcmp(e->immediate, ipx_local + 4, 6) != 0
                    && (memcmp(ipx_rx_data + i * 0x222, &ipx_init_pkt, 8) == 0
                        || memcmp(ipx_rx_data + i * 0x222, &ipx_mast_pkt, 8) == 0)) {
                dat_0f84da = memcmp(ipx_rx_data + i * 0x222, &ipx_init_pkt, 8) == 0;
                if (!dat_0f84da)
                    ipx_rx_seq = ((struct packet *)(ipx_rx_data + i * 0x222))->seq + 1;
                memcpy(ipx_peer, ipx_rx_hdr + i * 0x1E + 0x12, 4);
                memcpy(ipx_peer + 4, ipx_rx_hdr + i * 0x1E + 0x16, 6);
                *(unsigned short *)(ipx_peer + 0x10) = net_swap16(*(unsigned short *)(ipx_rx_hdr + i * 0x1E + 0x1C));
                ipx_listen(ipx_socket);
                ipx_resolve_target(ipx_peer);
                if (dat_0f84da) {
                    ipx_send_datagram(ipx_mast_pkt);
                } else {
                    ipx_ack_reply.seq = ipx_rx_seq - 1;
                    ipx_send_packet(ipx_peer, 0x40, (char *)&ipx_ack_reply);
                }
                if (!net_sync_control_state(dat_0f84da == 0))
                    return 0;
                if (!net_exchange_player_device(dat_0f84da == 0, 0))
                    return 0;
                return 1;
            }
            ipx_listen(ipx_socket);
        }
        ipx_relinquish_control();
        if (key_last_code() == 0x1B)
            return 0;
        now = get_ticks();
        if (now - last >= 1000) {
            if (++tries > 60)
                return 0;
            melee_message_banner((tries & 1 ? 4 : 1) & 0xFFFF, dat_0a9768);
            ipx_send_packet(ipx_bcast, 0x40, (char *)&ipx_init_pkt);
            last = now;
        }
    }
}
