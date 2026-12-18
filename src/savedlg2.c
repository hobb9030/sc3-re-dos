/* Save and load dialogs, SC3.EXE 0x173A0-0x1742F: the save directory prefix, the names of the
   save files (NNN.SAV, the search pattern *.SAV). */
#include "savedlg.h"

void set_save_dir(char *dir)
{
    save_dir = dir;
}

char *save_file_find_first(void)
{
    char buf[16];

    sprintf(buf, dat_0a5d10, save_dir);
    return game_path_join(5, buf);
}

char *save_file_name(int n)
{
    char buf[16];

    if (n < 0 && n > 999)
        return dat_0a5d04;
    sprintf(buf, dat_0a5d18, save_dir, n);
    return game_path_join(5, buf);
}
