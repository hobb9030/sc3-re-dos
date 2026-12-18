/* Reading and writing files by handle, SC3.EXE 0x6ABB0-0x6ACE7 (end of the
   module of files.c). */
#include "files.h"

int read_handle(int n, char *buf, int count)
{
    int c;

    if (count == 1) {
        if ((c = fgetc(file_table[n])) == -1)
            return 0;
        *buf = c;
        return 1;
    }
    return fread(buf, 1, count, file_table[n]);
}

int write_handle(int n, char *buf, int count)
{
    if (count == 1)
        return fputc(*(unsigned char *)buf, file_table[n]) != -1;
    return fwrite(buf, 1, count, file_table[n]);
}

int seek_handle(int n, long pos, int how)
{
    return fseek(file_table[n], pos, how);
}

long tell_handle(int n)
{
    return ftell(file_table[n]);
}

long handle_length(int n)
{
    return filelength(n);
}

int handle_putc(int c, int n)
{
    return fputc(c, file_table[n]);
}

int handle_getc(int n)
{
    return fgetc(file_table[n]);
}

int handle_printf(int n, char *fmt, ...)
{
    va_list a;
    int r;

    va_start(a, fmt);
    r = vfprintf(file_table[n], fmt, a);
    va_end(a);
    return r;
}

char *handle_gets(int n, char *buf, int size)
{
    *buf = 0;
    return fgets(buf, size, file_table[n]);
}
