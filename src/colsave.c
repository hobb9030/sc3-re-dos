/* Colonies, SC3.EXE 0x2E980-0x2EA2F: the COLO save chunk (the array as it is). */
#include <stdlib.h>
#include "colony.h"

void save_chunk_colo(void)
{
    save_write_raw(&colony_count, 4);
    save_write_raw(colony_list, colony_count * sizeof(struct colony));
    save_write_raw(&colony_time, 4);
}

void load_chunk_colo(void)
{
    load_read_raw(&colony_count, 4);
    free(colony_list);
    colony_list = malloc(colony_count * sizeof(struct colony));
    load_read_raw(colony_list, colony_count * sizeof(struct colony));
    load_read_raw(&colony_time, 4);
}
