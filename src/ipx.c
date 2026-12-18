/* IPX, SC3.EXE 0x439F0-0x43DDF: net_swap16, ipx_install_check, ipx_open_socket,
   ipx_get_local_address, ipx_resolve_target, ipx_alloc_rx_buffers, ipx_free_rx_buffers,
   ipx_relinquish_control, ipx_get_interval_marker, sub_043dd0. */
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

unsigned short net_swap16(unsigned short v)
{
    return (v & 0xFF) << 8 | (v & 0xFF00) >> 8;
}

int ipx_install_check(void)
{
    struct rmregs r;

    memset(&r, 0, sizeof(r));
    r.eax = 0x7A00;
    dpmi_real_int(0x2F, &r);
    if ((r.eax & 0xFF) != 0xFF)
        return 0;
    ipx_entry_seg = r.es;
    ipx_entry_off = r.edi;
    return 1;
}

unsigned short ipx_open_socket(unsigned short sock)
{
    struct rmregs r;
    char st;
    unsigned short s;

    memset(&r, 0, sizeof(r));
    r.eax = 0;
    r.ebx = 0;
    r.edx = net_swap16(sock);
    r.cs = ipx_entry_seg;
    r.ip = ipx_entry_off;
    dpmi_real_call(&r);
    st = r.eax;
    s = net_swap16(r.edx & 0xFFFF);
    if (st)
        s = 0;
    return s;
}

void ipx_get_local_address(char *addr)
{
    struct rmregs r;
    char *p;

    p = low_alloc(10);
    if (!p)
        return;
    memset(p, 0, 10);
    memset(&r, 0, sizeof(r));
    r.es = (unsigned)p >> 4 & 0xFFFF;
    r.esi = (unsigned)p & 0xF;
    r.ebx = 9;
    r.cs = ipx_entry_seg;
    r.ip = ipx_entry_off;
    dpmi_real_call(&r);
    memmove(addr, p, 4);
    memmove(addr + 4, p + 4, 6);
    memmove(addr + 10, p + 4, 6);
    free(p);
}

void ipx_resolve_target(char *t)
{
    struct rmregs r;
    char *p, *q, *s;
    unsigned short st;

    p = low_alloc(0x12);
    if (!p)
        return;
    q = p + 12;
    memmove(p, t, 4);
    s = t + 4;
    memmove(p + 4, s, 6);
    *(unsigned short *)(p + 10) = net_swap16(*(unsigned short *)(t + 0x10));
    r.es = (unsigned)p >> 4 & 0xFFFF;
    r.esi = (unsigned)p & 0xF;
    r.edi = r.esi + (unsigned)q - (unsigned)p;
    r.cs = ipx_entry_seg;
    r.ip = ipx_entry_off;
    r.ebx = 2;
    dpmi_real_call(&r);
    st = r.eax & 0xFF;
    if (st == 0)
        memmove(t + 10, q, 6);
    else
        memmove(t + 10, s, 6);
    free(p);
}

int ipx_alloc_rx_buffers(void)
{
    unsigned short i;
    char *p;
    int r;

    ipx_buf_total = 0;
    for (i = 0; i < 6u; i++)
        ipx_buf_total += ipx_bufs[i].size + 15 & ~15;
    p = low_alloc(ipx_buf_total);
    ipx_buf_block = p;
    if (!p) {
        r = 1;
        ipx_buf_total = 0;
    } else {
        for (i = 0; i < 6u; i++) {
            *ipx_bufs[i].slot = p;
            memset(p, 0, ipx_bufs[i].size);
            p += ipx_bufs[i].size + 15 & ~15;
        }
        r = 0;
    }
    return r;
}

int ipx_free_rx_buffers(void)
{
    return free(ipx_buf_block);
}

void ipx_relinquish_control(void)
{
    struct rmregs r;

    memset(&r, 0, sizeof(r));
    r.cs = ipx_entry_seg;
    r.ip = ipx_entry_off;
    r.ebx = 10;
    dpmi_real_call(&r);
}

unsigned ipx_get_interval_marker(void)
{
    struct rmregs r;

    memset(&r, 0, sizeof(r));
    r.cs = ipx_entry_seg;
    r.ip = ipx_entry_off;
    r.ebx = 8;
    dpmi_real_call(&r);
    return r.eax;
}

void sub_043dd0(void)
{
}
