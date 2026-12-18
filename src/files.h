/* Files by handle, SC3.EXE 0x6AA70-0x6ACE7: files.c, filesio.c, wip/fileswip.c. */
#ifndef FILES_H
#define FILES_H

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

extern FILE *file_table[20];
extern char *file_buf[20];
extern char file_small_buf[20][16];

void *low_alloc(unsigned size);
void ptr_set_owner(void *p, int flags);

void handle_set_buffer(int n, unsigned size);

#endif
