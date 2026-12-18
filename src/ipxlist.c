/* SC3.EXE 0x43DE0-0x43F7F: ipx_listen. */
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

void ipx_listen(int sock)
{
    struct rmregs r;
    unsigned short i;
    unsigned a;

    for (i = 0; i < 8; i++) {
        if (ipx_rx_ecb[i].inuse == 0) {
            memset(ipx_rx_data + i * 0x222, 0, 0x222);
            memset(&ipx_rx_ecb[i], 0, sizeof(struct ecb));
            ipx_rx_ecb[i].socket = net_swap16(sock);
            ipx_rx_ecb[i].nfrag = 2;
            a = (unsigned)(ipx_rx_hdr + i * 0x1E);
            ipx_far.off = a & 0xF;
            ipx_far.seg = a >> 4 & 0xFFFF;
            ipx_rx_ecb[i].frag[0].addr = ipx_far;
            ipx_rx_ecb[i].frag[0].size = 0x1E;
            a = (unsigned)(ipx_rx_data + i * 0x222);
            ipx_far.off = a & 0xF;
            ipx_far.seg = a >> 4 & 0xFFFF;
            ipx_rx_ecb[i].frag[1].addr = ipx_far;
            ipx_rx_ecb[i].frag[1].size = 0x222;
            memset(ipx_rx_hdr + i * 0x1E, 0, 0x1E);
            memset(&r, 0, sizeof(r));
            a = (unsigned)&ipx_rx_ecb[i];
            r.es = a >> 4 & 0xFFFF;
            r.ebx = 4;
            r.cs = ipx_entry_seg;
            r.ip = ipx_entry_off;
            r.esi = a & 0xF;
            dpmi_real_call(&r);
            if (r.eax & 0xFF) {
                ipx_last_error = r.eax & 0xFF;
                ipx_error_count++;
            }
        }
    }
}
