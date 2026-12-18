/* IPX, SC3.EXE 0x43F80-0x4421F: ipx_send_packet, ipx_close_socket, ipx_send_datagram. */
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

void ipx_send_packet(char *t, unsigned size, char *data)
{
    struct rmregs r;

    memset(ipx_tx_data, 0, 0x222);
    memcpy(ipx_tx_data, data, (unsigned short)size);
    memset(ipx_tx_hdr, 0, 0x1E);
    ipx_tx_hdr[5] = 4;
    memmove(ipx_tx_hdr + 6, t, 4);
    memmove(ipx_tx_hdr + 10, t + 4, 6);
    *(unsigned short *)(ipx_tx_hdr + 0x10) = net_swap16(*(unsigned short *)(t + 0x10));
    memset(ipx_tx_ecb, 0, sizeof(struct ecb));
    ipx_tx_ecb->socket = net_swap16(ipx_socket);
    memmove(ipx_tx_ecb->immediate, t + 10, 6);
    ipx_tx_ecb->nfrag = 2;
    ipx_far.off = (unsigned short)ipx_tx_hdr & 0xF;
    ipx_far.seg = (unsigned)ipx_tx_hdr >> 4 & 0xFFFF;
    ipx_tx_ecb->frag[0].addr = ipx_far;
    ipx_tx_ecb->frag[0].size = 0x1E;
    ipx_far.off = (unsigned short)ipx_tx_data & 0xF;
    ipx_far.seg = (unsigned)ipx_tx_data >> 4 & 0xFFFF;
    ipx_tx_ecb->frag[1].addr = ipx_far;
    ipx_tx_ecb->frag[1].size = size;
    memset(&r, 0, sizeof(r));
    r.es = (unsigned)ipx_tx_ecb >> 4 & 0xFFFF;
    r.esi = (unsigned)ipx_tx_ecb & 0xF;
    r.cs = ipx_entry_seg;
    r.ip = ipx_entry_off;
    r.ebx = 3;
    dpmi_real_call(&r);
    while (ipx_tx_ecb->inuse)
        ipx_relinquish_control();
}

void ipx_close_socket(unsigned short sock)
{
    struct rmregs r;

    memset(&r, 0, sizeof(r));
    r.ebx = 1;
    r.edx = net_swap16(sock);
    r.cs = ipx_entry_seg;
    r.ip = ipx_entry_off;
    dpmi_real_call(&r);
}

int ipx_send_datagram(struct packet p)
{
    if (ipx_socket) {
        if (ipx_acked == 0)
            ipx_exchange_frames();
        p.seq = ipx_tx_seq++;
        ipx_tx_pkt = p;
        ipx_acked = 0;
        ipx_send_packet(ipx_peer, 0x40, (char *)&p);
    }
    return 0;
}
