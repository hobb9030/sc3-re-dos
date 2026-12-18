/* Event queue, SC3.EXE 0x10230-0x1030F: save_chunk_queu, load_chunk_queu. The loop counter is
   `unsigned i`: with `int i` the join label after `x ? a : 0` is not aligned to 16 as in the
   original. The initialiser at 0x10310 that follows belongs to the story module
   (story_local_inits in names.csv). */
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
void sub_010010(void);

void save_chunk_queu(void)
{
    unsigned i;
    int e[2];

    save_write_raw(&queue_count, 4);
    for (i = 0; i < 32; i++) {
        e[0] = event_queue[i].fn ? (int)event_queue[i].fn - (int)sub_010010 : 0;
        e[1] = event_queue[i].day;
        save_write_raw(e, 8);
    }
}

void load_chunk_queu(void)
{
    unsigned i;
    int e[2];

    load_read_raw(&queue_count, 4);
    for (i = 0; i < 32; i++) {
        load_read_raw(e, 8);
        event_queue[i].fn = e[0] ? (int (*)(void))((int)sub_010010 + e[0]) : 0;
        event_queue[i].day = e[1];
    }
}
