/* CD drive slot and waiting for the CD, SC3.EXE 0x61BF0-0x61C4A (end of the
   module of system.c). */

extern int cd_drive;

void sound_bank_close(void);
char cd_check_drive(int arg);
void graphics_close(int mode);
void q_movie_close(void);

int cd_drive_get(void)
{
    return cd_drive;
}

void cd_drive_set(int d)
{
    cd_drive = d;
}

char cd_wait(int arg, char (*ask)(int))
{
    sound_bank_close();
    graphics_close(0);
    q_movie_close();
    while (!cd_check_drive(arg))
        if (!ask(arg))
            return 0;
    return 1;
}
