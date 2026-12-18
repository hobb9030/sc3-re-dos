/* Files by handle, SC3.EXE 0x6AA70-0x6AB1F (start of the module): a table of
   stdio streams indexed by their DOS handle (fileno), each with a buffer of its
   own (4 KB from the memory manager, or 16 bytes of a static table). The rest is
   in filebuf.c (handle_set_buffer) and filesio.c. */
#include "files.h"

int open_handle(char *name, char *mode)
{
    FILE *f;
    int n;

    if ((f = fopen(name, mode)) != 0) {
        n = fileno(f);
        file_table[n] = f;
        handle_set_buffer(n, 0x1000);
    } else {
        n = 0;
    }
    return n;
}

FILE *handle_file(int n)
{
    return file_table[n];
}

void handle_flush(int n)
{
    if (file_table[n])
        fflush(file_table[n]);
}

void close_handle(int n)
{
    if (file_table[n]) {
        fclose(file_table[n]);
        file_table[n] = 0;
    }
    if (file_buf[n]) {
        free(file_buf[n]);
        file_buf[n] = 0;
    }
}
