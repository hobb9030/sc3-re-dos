/* wcc386: -otxn -s -4r -zq -zc */
/* Serial port, SC3.EXE 0x456B0-0x45A3F: COM1-COM4 driven through the UART registers, a 1 KB ring buffer
   for sending and one for receiving, filled and emptied by the IRQ handler. The tables of the
   ports are static data in the code segment (-zc): these functions. */
#include <conio.h>
#include <i86.h>
#include <dos.h>

#pragma intrinsic(inp, outp, _disable, _enable)

#pragma pack(1)
struct serial {                     /* 0x4B bytes */
    int data, ier, iir, lcr, mcr, lsr, msr;
    char open;                      /* +0x1C */
    int vector;                     /* +0x1D */
    signed char irq_mask;           /* +0x21 */
    signed char old_pic;            /* +0x22 */
    signed char old_ier;            /* +0x23 */
    signed char old_mcr;            /* +0x24 */
    void (__interrupt __far *old_isr)(); /* +0x25 */
    char *tx_buf;                   /* +0x2B */
    int tx_head, tx_tail, tx_count; /* +0x2F */
    char *rx_buf;                   /* +0x3B */
    int rx_head, rx_tail, rx_count; /* +0x3F */
};
#pragma pack()
char net_abort_key_pressed(void);
int get_ticks(void);
int serial_tx_ready(int port);
void __interrupt __far serial_isr_com1(void);
void __interrupt __far serial_isr_com2(void);
void __interrupt __far serial_isr_com3(void);
void __interrupt __far serial_isr_com4(void);
void delay_ticks(int n);
void serial_irq_handler(struct serial *s);
void serial_putc(int port, unsigned char c);
void serial_rx_flush(int port);
void serial_tx_flush(int port);


extern struct serial serial_ports[4];
extern char serial_tx_bufs[], serial_rx_bufs[];

static const int port_base[4] = { 0x3F8, 0x2F8, 0x3E8, 0x2E8 };
static const signed char port_vector[4] = { 0x0C, 0x0B, 0x0C, 0x0B };
static const signed char port_irq[4] = { 4, 3, 4, 3 };
static const signed char line_ctrl[5] = { 3, 0x1A, 0x0A, 0x2A, 0x3A };

void serial_tx_flush(int port);
void serial_rx_flush(int port);
int serial_tx_ready(int port);
void serial_irq_handler(struct serial *s);
void delay_ticks(int n);
int get_ticks(void);
char net_abort_key_pressed(void);
void __interrupt __far serial_isr_com1(void);
void __interrupt __far serial_isr_com2(void);
void __interrupt __far serial_isr_com3(void);
void __interrupt __far serial_isr_com4(void);

int serial_port_open(int port)
{
    struct serial *s;

    if (port < 1 || port > 4)
        return 1;
    s = &serial_ports[port - 1];
    if (s->open)
        return 3;
    s->data = port_base[port - 1];
    s->ier = s->data + 1;
    s->iir = s->data + 2;
    s->lcr = s->data + 3;
    s->mcr = s->data + 4;
    s->lsr = s->data + 5;
    s->msr = s->data + 6;
    s->vector = port_vector[port - 1];
    s->irq_mask = 1 << port_irq[port - 1];
    s->old_ier = inp(s->ier);
    outp(s->ier, 0);
    if (inp(s->ier))
        return 2;
    _disable();
    s->old_pic = inp(0x21);
    outp(0x21, s->old_pic | s->irq_mask);
    _enable();
    s->rx_buf = serial_rx_bufs;
    s->tx_buf = serial_tx_bufs;
    serial_tx_flush(port);
    serial_rx_flush(port);
    s->old_isr = _dos_getvect(s->vector);
    switch (port) {
    case 1:
        _dos_setvect(s->vector, serial_isr_com1);
        break;
    case 2:
        _dos_setvect(s->vector, serial_isr_com2);
        break;
    case 3:
        _dos_setvect(s->vector, serial_isr_com3);
        break;
    case 4:
        _dos_setvect(s->vector, serial_isr_com4);
        break;
    }
    s->open = 1;
    outp(s->lcr, 3);
    _disable();
    s->old_mcr = inp(s->mcr);
    outp(s->mcr, s->old_mcr & 1 | 0x0A);
    _enable();
    outp(s->ier, 1);
    _disable();
    outp(0x21, inp(0x21) & ~s->irq_mask);
    _enable();
    return 0;
}

void serial_port_close(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open) {
        outp(s->mcr, s->old_mcr & ~1);
        outp(s->ier, s->old_ier);
        _disable();
        outp(0x21, inp(0x21) & ~s->irq_mask | s->old_pic & s->irq_mask);
        _enable();
        _dos_setvect(s->vector, s->old_isr);
        s->open = 0;
    }
}

void serial_set_baud(int port, int baud)
{
    struct serial *s;
    int d;

    s = &serial_ports[port - 1];
    if (s->open) {
        if (baud < 1)
            baud = 1;
        d = 115200 / baud;
        _disable();
        outp(s->lcr, inp(s->lcr) | 0x80);
        outp(s->data, d);
        outp(s->lcr, inp(s->lcr) & ~0x80);
        _enable();
    }
}

void serial_set_line_control(int port, unsigned char fmt, int stop)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open) {
        _disable();
        outp(s->lcr, (stop == 2 ? 4 : 0) | line_ctrl[fmt]);
        _enable();
    }
}

void sub_045970(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open) {
        outp(s->mcr, 0);
        delay_ticks(500);
        outp(s->mcr, 2);
        delay_ticks(500);
    }
}

void serial_rx_int_off(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open) {
        _disable();
        outp(s->mcr, inp(s->mcr) & ~1);
        _enable();
    }
}

void serial_rx_int_on(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open) {
        _disable();
        outp(s->mcr, inp(s->mcr) | 1);
        _enable();
    }
}

void serial_putc(int port, unsigned char c)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open) {
        while (!serial_tx_ready(port))
            ;
        _disable();
        s->tx_buf[s->tx_head++] = c;
        if (s->tx_head == 0x400)
            s->tx_head = 0;
        s->tx_count++;
        outp(s->ier, inp(s->ier) | 2);
        _enable();
    }
}


unsigned short serial_tx_pending(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open)
        return s->tx_count;
    return 0;
}

/* The string sender: matched with s = &serial_ports[...] (base loaded into a register) and
   `while (*str) serial_putc(port, *str++);` (the char kept in ah). */
void serial_write_str(int port, char *str)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open) {
        while (*str)
            serial_putc(port, *str++);
    }
}

void serial_write_str_delayed(int port, char *str, int each, int after)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open) {
        while (*str) {
            serial_putc(port, *str);
            str++;
            delay_ticks(each);
        }
        delay_ticks(after);
    }
}

signed char serial_getc_wait(int port)
{
    struct serial *s;
    signed char c;

    s = &serial_ports[port - 1];
    if (!s->open)
        return 0;
    while (s->rx_count == 0)
        ;
    _disable();
    c = s->rx_buf[s->rx_tail++];
    if (s->rx_tail == 0x400)
        s->rx_tail = 0;
    s->rx_count--;
    _enable();
    return c;
}

unsigned char serial_getc_nowait(int port)
{
    struct serial *s;
    unsigned char c;

    s = &serial_ports[port - 1];
    if (s->rx_count == 0 || !s->open) {
        c = 0;
    } else {
        _disable();
        c = s->rx_buf[s->rx_tail++];
        if (s->rx_tail == 0x400)
            s->rx_tail = 0;
        s->rx_count--;
        _enable();
    }
    return c;
}

void serial_read_line(int port, char *buf)
{
    struct serial *s;
    signed char c;

    s = &serial_ports[port - 1];
    if (s->open) {
        while (net_abort_key_pressed()) {
            if (s->rx_count) {
                c = serial_getc_wait(port);
                if (c == '\r') {
                    serial_getc_wait(port);
                    break;
                }
                if (c != 0 && c != '\n')
                    *buf++ = c;
            }
        }
    }
    *buf = 0;
}

int serial_tx_ready(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->tx_count < 0x400 || !s->open)
        return 1;
    return 0;
}

int sub_045ce0(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->tx_count == 0 || !s->open)
        return 1;
    return 0;
}

int serial_rx_empty(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->rx_count == 0 || !s->open)
        return 1;
    return 0;
}

int sub_045d40(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (!s->open)
        return 0;
    return s->rx_count;
}

void serial_wait_quiet(int port, int ticks)
{
    int end;

    end = get_ticks() + ticks;
    while (get_ticks() <= end && net_abort_key_pressed()) {
        if (serial_getc_nowait(port) & 0xFF)
            end = get_ticks() + 0x32;
    }
}

void serial_tx_flush(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    _disable();
    s->tx_count = 0;
    s->tx_head = 0;
    s->tx_tail = 0;
    _enable();
}

void serial_rx_flush(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    _disable();
    s->rx_count = 0;
    s->rx_head = 0;
    s->rx_tail = 0;
    _enable();
}

int serial_carrier_detect(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open)
        return inp(s->msr) & 0x80;
    return 0;
}

int sub_045e60(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open)
        return inp(s->msr) & 0x10;
    return 0;
}

int sub_045e90(int port)
{
    struct serial *s;

    s = &serial_ports[port - 1];
    if (s->open)
        return inp(s->msr);
    return 0;
}

void __interrupt __far serial_isr_com1(void)
{
    _disable();
    serial_irq_handler(&serial_ports[0]);
    _enable();
}

void __interrupt __far serial_isr_com2(void)
{
    _disable();
    serial_irq_handler(&serial_ports[1]);
    _enable();
}

void __interrupt __far serial_isr_com3(void)
{
    _disable();
    serial_irq_handler(&serial_ports[2]);
    _enable();
}

void __interrupt __far serial_isr_com4(void)
{
    _disable();
    serial_irq_handler(&serial_ports[3]);
    _enable();
}

void serial_irq_handler(struct serial *s)
{
    unsigned char id, c;

    while (!((id = inp(s->iir)) & 1)) {
        switch (id) {
        case 0:
            inp(s->msr);
            break;
        case 2:
            if (s->tx_count <= 0) {
                outp(s->ier, inp(s->ier) & ~2);
            } else if (inp(s->lsr) & 0x20) {
                outp(s->data, s->tx_buf[s->tx_tail++]);
                if (s->tx_tail == 0x400)
                    s->tx_tail = 0;
                s->tx_count--;
            }
            break;
        case 4:
            c = inp(s->data);
            if (s->rx_count < 0x400) {
                s->rx_buf[s->rx_head++] = c;
                if (s->rx_head == 0x400)
                    s->rx_head = 0;
                s->rx_count++;
            }
            break;
        case 6:
            inp(s->lsr);
            break;
        }
    }
    outp(0x20, 0x20);
}
