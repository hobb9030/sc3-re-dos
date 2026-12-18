/* Keyboard, SC3.EXE 0x61C50-0x62467: an own int 9 handler (key states, lock
   keys, key codes from scan code tables, a 16-key buffer with auto-repeat) or,
   with NORMAL in LEGEND.INI, DOS input with Ctrl-Break counted by int 1Bh/23h. */
#include <dos.h>
#include <conio.h>
#include <stdlib.h>

extern short key_ungot;
extern short break_count;
extern void (__interrupt __far *old_int1b)();
extern void (__interrupt __far *old_int23)();
extern void (__interrupt __far *old_int9)();
extern unsigned char key_scan;
extern char key_ext;
extern short kbuf_head, kbuf_tail;
extern unsigned char key_last_scan_code;
extern short key_last;
extern int key_down_time;
extern unsigned char key_state[128];
extern char key_caps, key_num, key_scroll, key_shift, key_ctrl, key_alt;
extern short key_table[0x59];
extern short key_table_shift[0x59];
extern short key_table_ctrl[0x59];
extern short key_table_alt[0x59];
extern int key_repeat_time;
extern unsigned char key_repeat_scan;
extern short kbuf[16];
extern char dat_0abc58[];               /* "NORMAL" */

int  ini_get_fallback(char *key, int index, char *out, int outmax);
int  get_ticks(void);
int  kbuf_pending(void);
int  kbuf_get(void);
void kbd_hook(void);
void kbd_unhook(void);

unsigned short bios_shift_state(void);
#pragma aux bios_shift_state = 0xB4 0x02 0x88 0xE6 0xCD 0x16 0x75 0x09 0x80 0xE6 0x0F 0xFE 0xCE 0x75 0x02 0x29 0xC0 0x30 0xE4 0x24 0x03 value [ax] modify [eax edx];

void __interrupt __far kbd_break_handler(void)
{
    break_count++;
}

void kbd_restore(void)
{
    if (old_int9) {
        kbd_unhook();
        return;
    }
    _dos_setvect(0x1B, old_int1b);
    _dos_setvect(0x23, old_int23);
}

void kbd_init(void)
{
    if (ini_get_fallback(dat_0abc58, 0, 0, 0) == -1) {
        kbd_hook();
    } else {
        old_int1b = _dos_getvect(0x1B);
        _dos_setvect(0x1B, kbd_break_handler);
        old_int23 = _dos_getvect(0x23);
        _dos_setvect(0x23, kbd_break_handler);
    }
    atexit(kbd_restore);
}

int key_pressed(void)
{
    if (old_int9) {
        if (kbuf_pending() || key_ungot)
            return 1;
        return 0;
    }
    if (kbhit() || key_ungot || break_count)
        return 1;
    return 0;
}

int key_get(void)
{
    union REGS r;
    int c;

    if (old_int9) {
        if (key_ungot) {
            c = key_ungot;
            key_ungot = 0;
        } else {
            c = kbuf_get();
        }
    } else if (break_count) {
        c = 3;
        r.x.eax = 0x0C00;
        break_count--;
        int386(0x21, &r, &r);
    } else if (key_ungot) {
        c = key_ungot;
        key_ungot = 0;
    } else {
        r.h.ah = 7;
        if ((c = int386(0x21, &r, &r) & 0xFF) == 0) {
            r.h.ah = 7;
            int386(0x21, &r, &r);
            c = r.h.al;
            c |= 0x100;
        }
    }
    return c;
}

int key_get_upper(void)
{
    int c;

    c = key_get();
    if (c >= 'a' && c <= 'z')
        c -= 0x20;
    return c;
}

void key_unget(int c)
{
    if (c > 0)
        key_ungot = c;
}

int poll_key(void)
{
    int c;

    if (key_pressed()) {
        c = key_get();
        if (c != ' ' && c != '\r')
            key_ungot = c;
    } else {
        c = 0;
    }
    return c;
}

int poll_input_event(void)
{
    if (key_pressed())
        return key_get();
    return 0;
}

void key_flush(void)
{
    if (old_int9) {
        key_ungot = 0;
        kbuf_head = 0;
        kbuf_tail = 0;
        key_last = 0;
        key_last_scan_code = 0;
        return;
    }
    while (poll_input_event())
        ;
}

int key_shift_state(void)
{
    if (old_int9)
        return key_shift;
    return bios_shift_state();
}

void __interrupt __far kbd_isr(void)
{
    unsigned char scan, b;
    short key;
    unsigned c;

    scan = inp(0x60);
    b = inp(0x61);
    outp(0x61, b | 0x80);
    outp(0x61, b);
    c = scan;
    if (c == 0xE0 || c == 0xE1) {
        key_ext = 1;
    } else if (scan != key_scan) {
        key_scan = scan;
        key = 0;
        if (scan & 0x80) {
            key_down_time = 0;
            c &= ~0x80;
            key_state[c] = 0;
            switch (c) {
            case 0x2A:
            case 0x36:
                key_shift = key_state[0x2A] || key_state[0x36];
                break;
            case 0x1D:
                key_ctrl = 0;
                break;
            case 0x38:
                key_alt = 0;
                break;
            }
        } else {
            key_last = 0;
            key_last_scan_code = scan;
            if (key_down_time == 0)
                key_down_time = get_ticks();
            key_state[key_scan] = 1;
            switch (key_scan) {
            case 0x3A:
                key_caps = !key_caps;
                break;
            case 0x46:
                key_scroll = !key_scroll;
                break;
            case 0x45:
                if (key_ctrl) {
                    key_last_scan_code = 0x7E;
                    key_last = 0x1FE;
                    key = 0x1FE;
                } else {
                    key_num = !key_num;
                }
                break;
            case 0x2A:
            case 0x36:
                key_shift = 1;
                break;
            case 0x1D:
                key_ctrl = 1;
                break;
            case 0x38:
                key_alt = 1;
                break;
            default:
                key = key_table[key_scan];
                if (key_ext && key_state[0x2A] && key_scan == 0x37) {
                    key_last_scan_code = 0x7F;
                    key_last = 0x1FF;
                    key = 0x1FF;
                } else if (key_ctrl) {
                    key = key_table_ctrl[key_scan];
                } else if (key_alt) {
                    key = key_table_alt[key_scan];
                } else if (key >= 'a' && key <= 'z') {
                    if (key_caps && !key_shift || !key_caps && key_shift)
                        key = key_table_shift[key_scan];
                } else if (key_scan >= 0x47 && key_scan <= 0x53) {
                    if (!key_ext && (key_num && !key_shift || !key_num && key_shift))
                        key = key_table_shift[key_scan];
                } else if (key_scan < sizeof(key_table_shift) / sizeof(short) && !key_ext && key_shift) {
                    key = key_table_shift[key_scan];
                }
                key_last = key;
                break;
            }
        }
        if (key) {
            kbuf[kbuf_head] = key;
            if (++kbuf_head >= sizeof(kbuf) / sizeof(kbuf[0]))
                kbuf_head = 0;
        }
        key_ext = 0;
    }
    outp(0x20, 0x20);
}

void kbd_hook(void)
{
    if (!old_int9) {
        old_int9 = _dos_getvect(9);
        _dos_setvect(9, kbd_isr);
    }
}

void kbd_unhook(void)
{
    if (old_int9) {
        _dos_setvect(9, old_int9);
        old_int9 = 0;
    }
}

int key_last_scan(void)
{
    return key_last_scan_code;
}

int key_last_code(void)
{
    return key_last;
}

int key_down(int scan)
{
    if (scan > 0 && scan < sizeof(key_state))
        return key_state[scan];
    return 0;
}

int kbuf_pending(void)
{
    return kbuf_head != kbuf_tail;
}

int kbuf_get(void)
{
    short c;

    do {
        while (!kbuf_pending())
            ;
    } while (key_scan == key_repeat_scan && get_ticks() < key_repeat_time);
    c = kbuf[kbuf_tail];
    if (++kbuf_tail >= sizeof(kbuf) / sizeof(kbuf[0]))
        kbuf_tail = 0;
    key_repeat_scan = key_scan;
    if (get_ticks() - key_down_time < 250)
        key_repeat_time = key_down_time + 250;
    else
        key_repeat_time = get_ticks() + 31;
    key_scan = 0;
    return c;
}
