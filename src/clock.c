/* Game clock and the GOLB save chunk, SC3.EXE 0x29140-0x2929F. Game time runs at
   clock_speed / 256 units per timer tick; world_day = world_time >> 16. */

#pragma pack(1)
struct golb_field {                 /* 6 bytes */
    void *p;
    short size;
};
#pragma pack()

extern struct golb_field golb_table[159];   /* in the code object */
extern int world_day, world_time;
extern int clock_speed, clock_ticks, clock_frac;
extern char clock_paused;

int  get_ticks(void);
void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);

char clock_is_paused(void)
{
    return clock_paused;
}

void clock_resume(void);

void clock_reset(void)
{
    world_day = 0;
    world_time = 0;
    clock_speed = 400;
    clock_resume();
}

void clock_pause(void)
{
    clock_paused = 1;
}

void clock_resume(void)
{
    clock_ticks = get_ticks();
    clock_paused = 0;
}

int clock_get_speed(void)
{
    return clock_speed;
}

void clock_set_speed(int speed)
{
    clock_speed = speed;
}

void clock_advance(void)
{
    int dt;

    if (!clock_paused) {
        dt = get_ticks() - clock_ticks;
        if (dt > 0) {
            clock_frac += dt * clock_speed;
            world_time += clock_frac >> 8;
            clock_frac &= 0xFF;
            world_day = world_time >> 16;
        }
    }
    clock_ticks = get_ticks();
}

void save_chunk_golb(void)
{
    int i;

    for (i = 0; i < 159; i++)
        save_write_raw(golb_table[i].p, golb_table[i].size);
}

void load_chunk_golb(void)
{
    int i;

    for (i = 0; i < 159; i++)
        load_read_raw(golb_table[i].p, golb_table[i].size);
}
