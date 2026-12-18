/* Event queue, SC3.EXE 0x10010-0x1022F: sub_010010, queue_clear, queue_schedule_event,
   queue_cancel_event, queue_is_scheduled, queue_run_due_events. */
struct qevent {
    int (*fn)(void);
    int day;
};

extern struct qevent event_queue[32];
extern int queue_count;
extern int world_day;
extern int dat_0ae574;                  /* the day the queue last ran */

void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);
void queue_cancel_event(int (*fn)(void));
void queue_schedule_event(int (*fn)(void), int delay);

/* the start of the code: saved callbacks are offsets from it */
void sub_010010(void)
{
}

void queue_clear(void)
{
    queue_count = 0;
}

void queue_schedule_event(int (*fn)(void), int delay)
{
    int i, n, day;

    if (fn == 0 || (unsigned)queue_count >= 32)
        return;
    day = world_day + delay;
    for (i = 0; i < queue_count; i++)
        if (day <= event_queue[i].day)
            break;
    for (n = queue_count; n > i; n--)
        event_queue[n] = event_queue[n - 1];
    event_queue[i].day = day;
    event_queue[i].fn = fn;
    queue_count++;
}

void queue_cancel_event(int (*fn)(void))
{
    int i;

    for (i = 0; i < queue_count; i++)
        if (fn == event_queue[i].fn)
            break;
    if (i < queue_count) {
        for (; i < queue_count; i++)
            event_queue[i] = event_queue[i + 1];
        event_queue[i].fn = 0;
        event_queue[i].day = 0;
        queue_count--;
    }
}

char queue_is_scheduled(int (*fn)(void))
{
    int i;

    for (i = 0; i < queue_count; i++)
        if (fn == event_queue[i].fn)
            return 1;
    return 0;
}

void queue_run_due_events(void)
{
    int i, r;
    int (*fn)(void);

    if (dat_0ae574 == world_day)
        return;
    dat_0ae574 = world_day;
    for (i = 0; i < queue_count && world_day >= event_queue[i].day;) {
        fn = event_queue[i].fn;
        r = fn();
        if (r == -1) {
            queue_cancel_event(fn);
        } else if (r > 0) {
            queue_cancel_event(fn);
            queue_schedule_event(fn, r);
        } else {
            event_queue[i].day = world_day;
            i++;
        }
    }
}
