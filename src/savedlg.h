/* Save and load dialogs, SC3.EXE 0x17170-0x17F5F: declarations shared by savedlg.c,
   savedlg2.c, savedlg3.c, savedlg4.c and wip/savdlwip.c. */
#ifndef SAVEDLG_H
#define SAVEDLG_H

#include <string.h>
#include "dlgeng.h"

#pragma pack(1)
struct ev {
    unsigned type;                  /* 1 key, 2 mouse move, 4 click */
    int key;                        /* +0x04: key code or mouse button */
    int f8;
    struct point pos;               /* +0x0C */
    int f10;
};

struct save_entry {                 /* 6 bytes, 1001 of them */
    short n;                        /* number of the file, -1 = end */
    char *name;                     /* its header */
};

struct find_t {                     /* DOS find buffer */
    char reserved[21];
    char attrib;
    unsigned short wr_time;
    unsigned short wr_date;
    unsigned long size;
    char name[13];                  /* +0x1E */
};
#pragma pack()

extern char dat_0a5d04[];           /* "" */
extern char dat_0a5d10[];           /* "%s*.SAV" */
extern char dat_0a5d18[];           /* "%s%03d.SAV" */
extern char dat_0a5d24[];           /* "r" */
extern char dat_0a5d28[];           /* "[New Save File]" */
extern char dat_0a5d38[];           /* "Save Game" */
extern char dat_0a5d44[];           /* " " */
extern char dat_0a5d48[];           /* "Overwrite previous saved game?" */
extern char dat_0a5d68[];           /* "Load Game" */
extern char dat_0a5d74[];           /* "Load game:" */
extern char dat_0affb0[];           /* "[Y/N]" */
extern char *save_dir;
extern struct sprite ui_dialog_title_save, ui_dialog_screen_save;
extern int ui_list_sel_y;
extern char *save_dir_name;
extern char *save_header;
extern int cursor_w;

void *load_font(int n);
int text_width(char *s);
void draw_text_shadowed(int color, int x, int y, char *s);
void push_draw_origin(short x, short y);
void pop_draw_origin(void);
short get_draw_depth(void);
void replace_color_rect(int x, int y, int w, int h, char from, char to);
void mouse_warp(short x, short y);
int set_color(short c);
int draw_line(short x1, short y1, short x2, short y2);
void delay_ticks(int n);
char sub_015ae0(struct point p, int x1, int y1, int x2, int y2);
int toupper(int c);
int sprintf(char *buf, char *fmt, ...);
int atoi(char *s);
void *malloc(int size);
int free(void *p);
char *game_path_join(int n, char *name);
int open_handle(char *name, char *mode);
int read_handle(int fh, void *buf, int n);
void close_handle(int fh);
unsigned _dos_findfirst(char *path, unsigned attr, struct find_t *f);
unsigned _dos_findnext(struct find_t *f);
char *clock_format(void);
void save_game(char *name);
void load_game(char *name);
void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);

int ui_draw_centered_text(int y, char *s);
char ui_confirm_yes_no(char *text, char *title);
void set_save_dir(char *dir);
char *save_file_find_first(void);
char *save_file_name(int n);
struct save_entry *enum_save_files(char with_new, int size);
void ui_draw_titled_dialog(char *title);
void ui_erase_titled_dialog(void);
int ui_select_from_list(struct save_entry *list);
char ui_input_name_dialog(char *name, int size);
void free_save_file_list(struct save_entry *list);
char any_save_file_exists(void);

#endif
