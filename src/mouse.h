/* Mouse and the cursor over the screen page, SC3.EXE 0x67030-0x68146:
   mouse.c, mousedrw.c and the drafts in wip/mousewip.c. */
#ifndef MOUSE_H
#define MOUSE_H

#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sprite.h"

extern short mouse_ready;
extern short mouse_on;
extern short cursor_hidden;
extern short draw_depth;
extern short draw_busy;
extern short mouse_track;
extern int mouse_timer;
extern char mouse_timer_on;
extern struct sprite cursor_bg;
extern struct sprite cursor_sprite;
extern short cursor_hot_x, cursor_hot_y;
extern short mcursor_w, mcursor_h;
extern signed char button_map[8];
extern int button_deadline;
extern short mcursor_x, mcursor_y;
extern short hide_y1, hide_y2, hide_x1, hide_x2;
extern short mouse_y, mouse_x;
extern char dat_0ac480[], dat_0ac4a0[];

void restore_text_mode(void);
void exit_game(int code);
int  get_ticks(void);
int  __cdecl AIL_register_timer(void (__cdecl *fn)(void));
void __cdecl AIL_set_timer_frequency(int h, int hz);
void __cdecl AIL_start_timer(int h);
void __cdecl AIL_stop_timer(int h);
void __cdecl AIL_release_timer_handle(int h);
void present_screen_cursor(void);
int  set_video_bank(int bank);

void install_mouse_hooks(void);
void mouse_shutdown(void);
void disable_drawing(void);
#ifndef MOUSECUR_C
/* far, __loadds, x in ecx, y in edx (mousecur.c); mouse.c takes its address through this
   near prototype, as the original does (mov edx, cs) */
void mouse_event_callback(void);
#endif
void __cdecl mouse_cursor_timer(void);
int  present_with_cursor(void);
int  cursor_hide_and_save(void);
int  cursor_hits_rect(short x, short y);
int  mouse_get_state(short *px, short *py);
int  mouse_buttons(void);

#endif
