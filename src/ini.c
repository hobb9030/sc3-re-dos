/* LEGEND.INI and command line settings, SC3.EXE 0x6246F-0x62C26.
   Settings are "KEY value value ..." lines; the command line is searched
   first, then the file. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char *ini_text;
extern int ini_text_size;
extern char cmdline_overrides[];
extern char *ini_text_pos;
extern char *ini_cmd_pos;
extern char *ini_found;
extern char dat_0abc60[], dat_0abc64[], dat_0abc6c[], dat_0abca0[], dat_0abca4[];
extern char dat_0abca8[], dat_0abcac[], dat_0abcb4[], dat_0abcb8[];

int  open_handle(char *name, char *mode);
int  read_handle(int fh, void *buf, int n);
int  write_handle(int fh, void *buf, int n);
void close_handle(int fh);
long handle_length(int fh);
void exit_game(int code);
void ptr_set_owner(void *p, int tag);
int  ini_get_fallback(char *key, int index, char *out, int outmax);

void load_ini_and_cmdline_overrides(int argc, char **argv, char *home)
{
    char path[32];
    char name[] = "LEGEND.INI";
    int fh, i;

    if (home == 0)
        return;
    if (*home) {
        fh = open_handle(name, dat_0abc60);
        if (fh == 0) {
            sprintf(path, dat_0abc64, home, name);
            fh = open_handle(path, dat_0abc60);
            if (fh == 0) {
                fprintf(stderr, dat_0abc6c);
                exit_game(1);
            }
        }
        ini_text_size = handle_length(fh) + 1;
        ini_text = malloc(ini_text_size);
        ptr_set_owner(ini_text, 5);
        read_handle(fh, ini_text, ini_text_size);
        ini_text[ini_text_size - 1] = 0;
        close_handle(fh);
    } else {
        ini_text = malloc(0x10);
        *ini_text = 0;
    }
    if (argc < 2)
        cmdline_overrides[0] = 0;
    else {
        strcpy(cmdline_overrides, argv[1]);
        for (i = 2; i < argc; i++) {
            strcat(cmdline_overrides, dat_0abca0);
            strcat(cmdline_overrides, argv[i]);
        }
    }
    strupr(ini_text);
    strupr(cmdline_overrides);
}

void ini_save(char *home)
{
    char path[32];
    char name[] = "LEGEND.INI";
    int fh;

    if (home == 0 || *home == 0)
        return;
    fh = open_handle(name, dat_0abca4);
    if (fh == 0) {
        sprintf(path, dat_0abc64, home, name);
        fh = open_handle(path, dat_0abca4);
        if (fh == 0)
            return;
    }
    ini_text_size = strlen(ini_text);
    write_handle(fh, ini_text, ini_text_size);
    close_handle(fh);
}

int char_in_set(int c, char *set)
{
    char *p;

    p = set;
    while (*p) {
        if (!c || (char)c == *p)
            return 1;
        p++;
    }
    return 0;
}

int ini_is_eol(signed char *p)
{
    if (p == 0 || char_in_set(*p, dat_0abca8))
        return 1;
    return 0;
}

char *ini_skip_field(char *set, signed char *s)
{
    signed char *p;
    int found, n;

    p = s;
    found = 0;
    n = 0;
    for (; !ini_is_eol(p); p++, n++) {
        if (char_in_set(*p, set))
            found = 1;
        else if (found)
            break;
    }
    return s + n;
}

void ini_copy_field(char *dst, int max, signed char *src)
{
    int i;

    for (i = 0; i < max && !char_in_set(*src, dat_0abcac); ++i, ++src)
        dst[i] = *src;
    dst[i] = 0;
}

int ini_get(char *text, char *key, int index, char *out, int outmax)
{
    signed char *p;
    int i;

    if (out)
        *out = 0;
    if (text == 0 || key == 0) {
        ini_found = 0;
        return -1;
    }
    p = text;
    for (;;) {
        p = strstr(p, key);
        if (p == 0) {
            ini_found = 0;
            return -1;
        }
        if (char_in_set(p[strlen(key)], dat_0abcac))
            break;
        while (!ini_is_eol(p))
            p++;
        p++;
    }
    ini_found = p;
    for (i = 1; i <= index && !ini_is_eol(p); i++)
        p = ini_skip_field(dat_0abcb4, p);
    if (ini_is_eol(p)) {
        ini_found = 0;
        return 0;
    }
    if (out)
        ini_copy_field(out, outmax, p);
    return atoi(p);
}

void ini_delete(char *key)
{
    char *p, *e;

    if (key == 0 || *key == 0)
        return;
    if (ini_get_fallback(key, 1, 0, 0) < 0)
        return;
    e = p = strstr(ini_text, key);
    while (p != ini_text && !ini_is_eol(p - 1))
        p--;
    while (!ini_is_eol(e++))
        ;
    e++;
    ini_text_size -= e - p;
    memmove(p, e, strlen(e) + 1);
    ini_text = realloc(ini_text, ini_text_size + 16);
}

void ini_set(short at_end, char *line)
{
    char key[0x50];
    char *d, *s;
    unsigned short len;
    int old;

    if (line == 0 || *line == 0)
        return;
    d = key;
    s = line;
    while (!char_in_set(*s, dat_0abcb8))
        *d++ = *s++;
    *d = 0;
    strupr(key);
    ini_delete(key);
    old = ini_text_size;
    len = strlen(line);
    ini_text_size = strlen(ini_text) + len;
    ini_text = realloc(ini_text, ini_text_size + 16);
    if (at_end)
        strcat(ini_text, line);
    else {
        memmove(ini_text + len, ini_text, old);
        memmove(ini_text, line, len);
    }
    strupr(ini_text);
    ini_text[ini_text_size] = 0;
}

int ini_get_next(char *key, int index, char *out, int outmax)
{
    int r;

    r = ini_get(ini_cmd_pos, key, index, out, outmax);
    ini_cmd_pos = ini_found;
    if (r != -1) {
        ini_cmd_pos += strlen(key);
        if (ini_found)
            return r;
    }
    r = ini_get(ini_text_pos, key, index, out, outmax);
    ini_text_pos = ini_found;
    if (r != -1)
        ini_text_pos += strlen(key);
    if (ini_found)
        return r;
    return -1;
}

void ini_rewind(void)
{
    ini_cmd_pos = cmdline_overrides;
    ini_text_pos = ini_text;
}

int ini_get_fallback(char *key, int index, char *out, int outmax)
{
    int r;

    r = ini_get(cmdline_overrides, key, index, out, outmax);
    if (r == -1)
        r = ini_get(ini_text, key, index, out, outmax);
    return r;
}

int ini_find_next(char *key, int index, char *out, int outmax)
{
    int r;

    r = ini_get(ini_cmd_pos, key, index, out, outmax);
    ini_cmd_pos = ini_found;
    if (r != -1 && ini_found)
        return r;
    r = ini_get(ini_text_pos, key, index, out, outmax);
    ini_text_pos = ini_found;
    if (ini_found)
        return r;
    return -1;
}

void ini_free(void)
{
    if (ini_text) {
        free(ini_text);
        ini_text = 0;
        cmdline_overrides[0] = 0;
    }
}
