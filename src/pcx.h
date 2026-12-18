/* Screenshots, SC3.EXE 0x647F0-0x64C4F: pcx.c, pcxshot.c and the draft in
   wip/pcxwip.c. A 256-colour PCX writer, a PC speaker beep, the screenshot key
   (0x1FF: SCREENnn.PCX of the whole 640x480 screen) and poll_event, which takes
   one event from the keyboard or the mouse (left button = space, right = Esc). */
#ifndef PCX_H
#define PCX_H

#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "sprite.h"

#pragma pack(1)
struct pcx_header {                 /* 0x80 bytes */
    char manufacturer;              /* 10 */
    char version;                   /* 5 */
    char encoding;                  /* 1 = RLE */
    char bits;                      /* 8 */
    short xmin, ymin, xmax, ymax;
    short hdpi, vdpi;
    char ega[48];
    char reserved;
    char planes;
    short bytes_per_line;
    short palette_info;
    short hscreen, vscreen;
    char filler[54];
};
#pragma pack()

extern unsigned char palette_lut[768];
extern char dat_0abcf8[];           /* "wb" */
extern char dat_0abcfc[];           /* "SCREEN%02u.PCX" */

int open_handle(char *name, char *mode);
void close_handle(int n);
int write_handle(int n, char *buf, int count);
int handle_putc(int c, int n);
int remove(const char *name);
void delay_ticks(int n);
int key_pressed(void);
int key_get(void);
void key_unget(int c);
int mouse_buttons(void);
int file_exists(char *path);
void push_draw_origin(short x, short y);
void pop_draw_origin(void);
int mem_lock(unsigned *h);
int mem_unlock(unsigned *h);
int pcx_write_rle_pair(int fh, int count, int c);
int write_pcx_file(char *name, unsigned char *pixels, signed char *pal, int w, int h);
void pc_speaker_beep(int divisor, int ticks);
void save_screenshot_pcx(void);
int poll_event(void);

#endif
