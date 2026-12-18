/* Asset files and file helpers, SC3.EXE 0x66D70-0x66FD4: the directories of the game,
   numbered asset files (base name, number, extension of the kind; on the hard disk or in a
   game directory), and thin wrappers of the handle functions of files.c. */
#include <stdio.h>
#include <string.h>

extern char *asset_base;
extern char *game_paths[6];
extern char *asset_ext[];
extern char path_buf[], asset_path_buf[];
extern char dat_0ac1e0[];               /* "" */
extern char dat_0ac1fc[];               /* "%s\%s" */
extern char dat_0ac204[];               /* "%s%03d.%s" */
extern char dat_0ac210[];               /* "rb" */

int  dos_access(char *path, int mode);
int  open_handle(char *name, char *mode);
void close_handle(int n);
int  read_handle(int n, char *buf, int count);
int  write_handle(int n, char *buf, int count);
int  seek_handle(int n, long pos, int how);
long handle_length(int n);
int  handle_putc(int c, int n);
int  handle_getc(int n);

void set_ini_base(char *base)
{
    asset_base = base;
}

void set_game_path(int n, char *path)
{
    signed char *p;

    if (*path) {
        p = (signed char *)path + strlen(path) - 1;
        if (*p == '\\')
            *p = 0;
    }
    game_paths[n] = path;
}

int file_exists(char *path)
{
    return dos_access(path, 4) == 0;
}

char *game_path_join(int n, char *name)
{
    char *dir;

    dir = game_paths[n];
    if (*dir)
        sprintf(path_buf, dat_0ac1fc, dir, name);
    else
        strcpy(path_buf, name);
    return path_buf;
}

char *build_asset_path(int kind, int n)
{
    if (asset_base == 0)
        return dat_0ac1e0;
    sprintf(asset_path_buf, dat_0ac204, asset_base, n, asset_ext[kind]);
    if (file_exists(asset_path_buf))
        return asset_path_buf;
    return game_path_join(kind, asset_path_buf);
}

int open_asset_file(int kind, int n)
{
    if (asset_base == 0)
        return 0;
    return open_handle(build_asset_path(kind, n), dat_0ac210);
}

long file_length(int fh)
{
    return handle_length(fh);
}

void seek_asset(int fh, long pos)
{
    seek_handle(fh, pos, 0);
}

int file_getc(int fh)
{
    return handle_getc(fh);
}

int file_read_word(int fh)
{
    unsigned short v;

    if (read_handle(fh, (char *)&v, 2))
        return v;
    return -1;
}

int file_read(int fh, void *buf, int n)
{
    return read_handle(fh, buf, n);
}

unsigned file_read_items(int fh, void *buf, unsigned size, unsigned count)
{
    return (unsigned)read_handle(fh, buf, size * count) / size;
}

int file_gets(int fh, signed char *buf, int n)
{
    int c;

    while (--n >= 0) {
        if ((c = handle_getc(fh)) == -1)
            return 0;
        if ((*buf++ = c) == '\n')
            break;
    }
    return 1;
}

int file_putc(int fh, int c)
{
    return handle_putc(fh, c);
}

int file_write_word(int fh, short v)
{
    return write_handle(fh, (char *)&v, 2);
}

int file_write(int fh, void *buf, int n)
{
    return write_handle(fh, buf, n);
}

unsigned file_write_items(int fh, void *buf, unsigned size, unsigned count)
{
    return (unsigned)write_handle(fh, buf, size * count) / size;
}

void file_close(int fh)
{
    close_handle(fh);
}
