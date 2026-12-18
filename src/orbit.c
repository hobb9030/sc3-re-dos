/* The orbit view, SC3.EXE 0x19210-0x1942F (the module starts at 0x19200 with an int in _TEXT,
   orbit_code_static): entering the orbit of a planet (RU, research and stored objects
   collected), the crew slots highlighted one after the other. */
extern short orbit_planet;
extern short orbit_selected;
extern int orbit_blink_slot;
extern int orbit_blink_time;
extern void (*orbit_drag_callback)(void);
extern int orbit_drag_arg;
extern short orbit_crew_items[17];

void planet_set_flag(short n, unsigned short flag, char on);
void *colony_find(short planet);
signed char colony_get_race(short planet);
void race_set_flag(signed char r, unsigned short flag, char on);
void colony_collect_ru(void);
void colony_collect_stored_object(void);
void colony_collect_research(void);
void digsite_collect(void);
void ui_post_event(int type, int arg);
void clock_pause(void);
void clock_resume(void);
void play_sfx(unsigned short sfx, int a, int b);
void draw_begin(void);
void draw_end(void);
void widget2_set_flags(int n, unsigned short f, char on);
int get_ticks(void);

char colony_actions_available(void)
{
    return 1;
}

void orbit_enter_planet(short planet)
{
    orbit_planet = planet;
    planet_set_flag(planet, 6, 1);
    if (colony_find(orbit_planet))
        race_set_flag(colony_get_race(orbit_planet), 1, 1);
    colony_collect_ru();
    colony_collect_stored_object();
    colony_collect_research();
    digsite_collect();
    ui_post_event(0x4000, 0x14);
}

void galaxy_post_refresh(void)
{
    ui_post_event(0x4000, 0x15);
}

void sub_0192b0(void)
{
    orbit_blink_slot = 0;
    clock_pause();
    play_sfx(0xF18, 1, 0);
}

void orbit_clear_crew_highlight(void)
{
    int n;

    draw_begin();
    for (n = 0x11; n != 0x22; n++)
        widget2_set_flags(n, 4, 0);
    if (orbit_crew_items[orbit_selected] != -1)
        widget2_set_flags(orbit_selected, 4, 1);
    orbit_blink_slot = -1;
    draw_end();
    clock_resume();
}

void orbit_blink_crew_highlight(void)
{
    if (orbit_blink_slot != -1 && get_ticks() - orbit_blink_time > 100) {
        orbit_blink_time = get_ticks();
        if (orbit_crew_items[orbit_blink_slot] != -1)
            widget2_set_flags(orbit_blink_slot + 0x11, 4, 0);
        if (++orbit_blink_slot != -1 && orbit_crew_items[orbit_blink_slot] != -1)
            widget2_set_flags(orbit_blink_slot + 0x11, 4, 0);
        if (orbit_blink_slot >= 0x11 || orbit_crew_items[orbit_blink_slot] == -1)
            orbit_blink_slot = 0;
        if (orbit_crew_items[orbit_blink_slot] != -1)
            widget2_set_flags(orbit_blink_slot + 0x11, 4, 1);
    }
}

void sub_019420(void (*f)(void), int arg)
{
    orbit_drag_callback = f;
    orbit_drag_arg = arg;
}
