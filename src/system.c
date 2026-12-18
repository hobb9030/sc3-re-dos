/* Start-up and small helpers, SC3.EXE 0x61750-0x61A96: the critical error
   handler, start-up and quit, string helpers, date and time, the 100 Hz
   timer. The CD functions after them are in cd.c and wip/cdfind.c. */
#include <ctype.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern void (__interrupt __far *old_int24)();
extern int game_running;
extern char dat_0abc08[], dat_0abc18[], dat_0abc28[];
extern int timer_handle;
extern int timer_ticks;
extern int timer_deadline;

void mem_init(void);
void load_ini_and_cmdline_overrides(int argc, char **argv, char *env);
void kbd_init(void);
void timer_init(void);
void graphics_close(int mode);
void font_cache_free_all(void);
void exit_game(int code);
void AIL_startup(void);
void AIL_shutdown(void);
#pragma aux AIL_shutdown modify [eax ebx ecx edx];
void __cdecl AIL_delay(int ticks);
int  __cdecl AIL_register_timer(void (*fn)(void));
void __cdecl AIL_set_timer_frequency(int h, int hz);
void __cdecl AIL_start_timer(int h);
void __cdecl AIL_stop_timer(int h);
void __cdecl AIL_release_timer_handle(int h);
int  get_ticks(void);

char __interrupt __far crit_error_handler(void)
{
    return 1;
}

void crit_handler_restore(void)
{
    _dos_setvect(0x24, old_int24);
}

void crit_handler_install(void)
{
    old_int24 = _dos_getvect(0x24);
    _dos_setvect(0x24, crit_error_handler);
    atexit(crit_handler_restore);
}

void sound_shutdown(void)
{
    AIL_shutdown();
}

void system_init(int argc, char **argv, char *env)
{
    mem_init();
    load_ini_and_cmdline_overrides(argc, argv, env);
    kbd_init();
    crit_handler_install();
    AIL_startup();
    AIL_delay(2);
    atexit(sound_shutdown);
    timer_init();
}

void game_quit(void)
{
    game_running = 0;
    font_cache_free_all();
    graphics_close(1);
    exit_game(0);
}

int str_prefix_match(signed char *s, signed char *prefix)
{
    while (*prefix) {
        if (tolower(*s) != tolower(*prefix))
            break;
        s++;
        prefix++;
    }
    return *prefix == 0;
}

int parse_hex(signed char *s)
{
    int v, d;

    for (v = 0; *s == ' '; s++)
        ;
    for (;;) {
        if (*s >= '0' && *s <= '9')
            d = *s - '0';
        else if (*s >= 'A' && *s <= 'F')
            d = *s - 'A' + 10;
        else if (*s >= 'a' && *s <= 'f')
            d = *s - 'a' + 10;
        else
            break;
        v <<= 4;
        v |= d;
        s++;
    }
    return v;
}

char *date_string(char *buf)
{
    time_t t;
    struct tm *tm;

    t = time(0);
    tm = localtime(&t);
    sprintf(buf, dat_0abc08, tm->tm_mon + 1, tm->tm_mday, tm->tm_year);
    return buf;
}

char *time_string(char *buf)
{
    time_t t;
    struct tm *tm;

    t = time(0);
    tm = localtime(&t);
    sprintf(buf, dat_0abc18, tm->tm_hour, tm->tm_min, tm->tm_sec);
    return buf;
}

void set_timer(int t)
{
    timer_deadline = get_ticks() + t;
}

int timer_expired(void)
{
    return get_ticks() > timer_deadline;
}

void delay_ticks(int n)
{
    int last, same, now;

    last = 0;
    same = 0;
    n += get_ticks();
    do {
        now = get_ticks();
        if (last == now)
            same++;
        else {
            last = now;
            same = 0;
        }
    } while (now < n && same < 1500000);
}

void timer_tick(void)
{
    timer_ticks += 10;
}

void timer_shutdown(void)
{
    AIL_stop_timer(timer_handle);
    AIL_release_timer_handle(timer_handle);
}

void timer_init(void)
{
    timer_handle = AIL_register_timer(timer_tick);
    if (timer_handle == -1) {
        printf(dat_0abc28);
        exit_game(20);
    }
    AIL_set_timer_frequency(timer_handle, 100);
    AIL_start_timer(timer_handle);
    atexit(timer_shutdown);
}

int get_ticks(void)
{
    return timer_ticks;
}
