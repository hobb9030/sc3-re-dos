/* Game over screen, SC3.EXE 0x601B0-0x602A0. */

extern char *game_over_messages[22];
extern char dat_0abbdc[], dat_0abbf4[];
extern unsigned char palette_lut[768];

void melee_play_menu_music(void);
void draw_begin(void);
void draw_end(void);
void fade_out_palette(unsigned char *pal, short steps);
void clear_screen(short color);
void set_draw_origin(short x, short y);
void draw_picture_id(unsigned id);
void commit_palette(void);
void interface_enter_fullscreen(char full);
void interface_leave_fullscreen(void);
void interface_stop(void);
int  push_text_context(int x1, int y1, int x2, int y2);
void pop_text_context(int ctx);
void text_context_select(int ctx);
void set_text_context(int ctx, int font, int fg, int bg);
void __cdecl text_printf(char *fmt, ...);
int  poll_event(void);

void game_over_screen(char *text);

char *game_over_message(short n)
{
    if (n >= 0 && n < sizeof(game_over_messages) / sizeof(game_over_messages[0]))
        return game_over_messages[n];
    return dat_0abbdc;
}

void game_over_show(short n)
{
    game_over_screen(game_over_message(n));
}

void game_over_screen(char *text)
{
    int ctx;

    melee_play_menu_music();
    draw_begin();
    fade_out_palette(palette_lut, 1);
    clear_screen(0);
    draw_end();
    draw_begin();
    set_draw_origin(0, 0);
    draw_picture_id(1);
    commit_palette();
    interface_enter_fullscreen(1);
    ctx = push_text_context(0x50, 0x78, 0x230, 0x140);
    text_context_select(ctx);
    set_text_context(ctx, 1, 0xF, -1);
    text_printf(dat_0abbf4, text);
    draw_end();
    while (!poll_event())
        ;
    pop_text_context(ctx);
    interface_leave_fullscreen();
    interface_stop();
}
