/* Modem and null-modem link, SC3.EXE 0x46060-0x4672F: modem_flush_and_enable_rx, modem_init,
   modem_set_auto_answer, modem_dial, modem_hangup, null_modem_role_handshake,
   modem_result_to_text, net_serial_connect, net_link_close. */
#include <string.h>

#pragma intrinsic(strcpy)

struct s6 {
    char b[6];
};

struct s8 {
    char b[8];
};

extern int serial_port, serial_baud, modem_mode;
extern char modem_number[];
extern char link_kind;
extern short dat_0f84da;
extern char *modem_results[9];
extern char dat_0a97ec[], dat_0a9800[], dat_0a9808[], dat_0a981c[], dat_0a9824[], dat_0a982c[];
extern char dat_0a9838[], dat_0a983c[], dat_0a9844[];
extern char dat_0a984c[], dat_0a9854[], dat_0a9868[], dat_0a9884[], dat_0a98a0[], dat_0a9898[];
extern char dat_0a97a8[], dat_0a97d8[], dat_0a97e0[];
extern struct s6 dat_0a97b4;
extern struct s8 dat_0a9798;

int serial_port_open(int port);
void serial_port_close(int port);
void serial_set_baud(int port, int baud);
void serial_set_line_control(int port, unsigned char fmt, int stop);
void serial_rx_int_off(int port);
void serial_rx_int_on(int port);
void serial_putc(int port, unsigned char c);
unsigned short serial_tx_pending(int port);
void serial_write_str_delayed(int port, char *str, int each, int after);
unsigned char serial_getc_nowait(int port);
void serial_read_line(int port, char *buf);
int serial_rx_empty(int port);
void serial_wait_quiet(int port, int ticks);
void serial_tx_flush(int port);
void serial_rx_flush(int port);
int serial_carrier_detect(int port);
void delay_ticks(int n);
int get_ticks(void);
char net_abort_key_pressed(void);
int clear_screen(short color);
void melee_message_banner(int kind, char *s);
int sprintf(char *buf, char *fmt, ...);
int atoi(char *s);
int str_prefix_match(signed char *s, signed char *prefix);
char net_sync_control_state(char master);
char net_exchange_player_device(char send_first, char one_way);
int net_link_close(unsigned char quiet);

void modem_flush_and_enable_rx(int port)
{
    serial_rx_flush(port);
    serial_tx_flush(port);
    serial_rx_int_on(port);
    delay_ticks(500);
}

void modem_init(int port)
{
    modem_flush_and_enable_rx(port);
    clear_screen(0);
    melee_message_banner(1, dat_0a97ec);
    serial_write_str_delayed(port, dat_0a9800, 10, 1500);
    serial_write_str_delayed(port, dat_0a9808, 10, 1000);
}

void modem_set_auto_answer(int port)
{
    serial_rx_int_on(port);
    serial_tx_flush(port);
    serial_write_str_delayed(port, dat_0a981c, 10, 1000);
    serial_rx_flush(port);
}

void modem_dial(int port, char *number)
{
    char buf[80];

    serial_tx_flush(port);
    sprintf(buf, dat_0a9824, number);
    serial_write_str_delayed(port, buf, 10, 2000);
    serial_rx_flush(port);
}

void modem_hangup(int port, unsigned char quiet)
{
    if (!quiet)
        melee_message_banner(1, dat_0a982c);
    if (serial_carrier_detect(port)) {
        serial_write_str_delayed(port, dat_0a9838, 10, 1500);
        serial_write_str_delayed(port, dat_0a983c, 10, 1500);
    }
    serial_write_str_delayed(port, dat_0a9844, 10, 1000);
    serial_write_str_delayed(port, dat_0a9800, 10, 0);
    serial_rx_flush(port);
    serial_tx_flush(port);
    serial_rx_int_off(port);
}

char null_modem_role_handshake(void)
{
    unsigned char c;

    serial_putc(serial_port, 0xC4);
    serial_putc(serial_port, dat_0f84da ? 1 : 2);
    do {
        if (!net_abort_key_pressed())
            return 0;
    } while (serial_getc_nowait(serial_port) != 0xC4);
    do {
        c = serial_getc_nowait(serial_port);
        if (!net_abort_key_pressed())
            return 0;
    } while (c != 1 && c != 2);
    return dat_0f84da ? c == 2 : c == 1;
}

void modem_result_to_text(signed char *buf)
{
    int n;

    if (buf[0] >= '0' && buf[0] <= '9') {
        n = atoi((char *)buf);
        if (n < 0) {
            *(struct s6 *)buf = dat_0a97b4;
            return;
        }
        if ((unsigned)n >= 9) {
            *(struct s8 *)buf = dat_0a9798;
            return;
        }
        strcpy((char *)buf, modem_results[n]);
    }
}

int net_serial_connect(void)
{
    char line[80];
    char ok;
    signed char got;
    int deadline, blink;

    clear_screen(0);
retry:
    ok = 0;
    if (serial_port_open(serial_port))
        return 0;
    serial_set_baud(serial_port, serial_baud);
    serial_set_line_control(serial_port, 0, 1);
    serial_rx_int_off(serial_port);
    serial_rx_int_on(serial_port);
    serial_rx_int_off(serial_port);
    if (link_kind == (char)2)
        modem_init(serial_port);
    switch (modem_mode) {
    case 1:
        clear_screen(0);
        melee_message_banner(1, dat_0a984c);
        modem_dial(serial_port, modem_number);
        dat_0f84da = 1;
        break;
    case 2:
        clear_screen(0);
        melee_message_banner(1, dat_0a9854);
        modem_set_auto_answer(serial_port);
        dat_0f84da = 0;
        break;
    case 3:
        clear_screen(0);
        melee_message_banner(1, dat_0a9868);
        modem_flush_and_enable_rx(serial_port);
        break;
    }
    if (link_kind == (char)1) {
        deadline = get_ticks() + 1000;
        got = 0;
        blink = 0;
        while (!ok) {
            if (!net_abort_key_pressed())
                return 0;
            if (get_ticks() >= deadline) {
                blink++;
                melee_message_banner((blink & 1 ? 4 : 1) & 0xFFFF, dat_0a9868);
                deadline = get_ticks() + 1000;
            }
            if (!serial_rx_empty(serial_port)) {
                while (!serial_rx_empty(serial_port)) {
                    got = serial_getc_nowait(serial_port);
                    if (got == 1 || got == 2)
                        ok = 1;
                    if (!net_abort_key_pressed())
                        return 0;
                }
                if (got == 2) {
                    dat_0f84da = 1;
                    serial_putc(serial_port, 1);
                    delay_ticks(500);
                } else {
                    dat_0f84da = 0;
                }
            } else if (serial_tx_pending(serial_port) < 0x3FF) {
                serial_putc(serial_port, 2);
            }
        }
    } else {
        deadline = get_ticks() + 1000;
        blink = 0;
        while (!ok) {
            if (!net_abort_key_pressed())
                return 0;
            if (get_ticks() >= deadline) {
                blink++;
                melee_message_banner((blink & 1 ? 4 : 1) & 0xFFFF, dat_0a9884);
                deadline = get_ticks() + 1000;
            }
            if (!serial_rx_empty(serial_port)) {
                serial_read_line(serial_port, line);
                modem_result_to_text((signed char *)line);
                melee_message_banner(0, line);
                if (str_prefix_match((signed char *)line, (signed char *)dat_0a97a8)
                        || str_prefix_match((signed char *)line, (signed char *)&dat_0a97b4)
                        || str_prefix_match((signed char *)line, (signed char *)dat_0a9898)
                        || str_prefix_match((signed char *)line, (signed char *)dat_0a97d8)
                        || str_prefix_match((signed char *)line, (signed char *)dat_0a97e0)) {
                    delay_ticks(1000);
                    return 0;
                }
                if (str_prefix_match((signed char *)line, (signed char *)&dat_0a9798)) {
                    clear_screen(0);
                    ok = 1;
                    melee_message_banner(1, dat_0a98a0);
                }
            }
        }
    }
    if (link_kind == (char)1 && ok && !null_modem_role_handshake()) {
        net_link_close(0);
        goto retry;
    }
    if (!net_sync_control_state(dat_0f84da))
        return 0;
    if (!net_exchange_player_device(dat_0f84da, 0))
        return 0;
    serial_wait_quiet(serial_port, 0x32);
    return ok;
}

int net_link_close(unsigned char quiet)
{
    if (link_kind == (char)2)
        modem_hangup(serial_port, quiet);
    serial_port_close(serial_port);
    return 1;
}
