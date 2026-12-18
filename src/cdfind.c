/* SC3.EXE 0x61AE0-0x61BEF: cd_find. */
#include <dos.h>

char *game_path_join(int dir, char *name);
char *build_asset_path(int dir, int n);
int  file_exists(char *path);
void cd_drive_set(int d);
extern char dat_0abc54[];

char *cd_find(int pref)
{
    char *p;

    cd_spin_up();
    switch (pref) {
    case 1:
        if (file_exists(p = build_asset_path(3, 1))) {
            cd_drive_set(1);
            goto done;
        }
    case 2:
        if (file_exists(p = build_asset_path(3, 2))) {
            cd_drive_set(2);
            goto done;
        }
    case 3:
        if (file_exists(p = build_asset_path(3, 3))) {
            cd_drive_set(3);
            goto done;
        }
    }
    if (file_exists(p = build_asset_path(3, 1))) {
        cd_drive_set(1);
        goto done;
    }
    if (file_exists(p = build_asset_path(3, 2))) {
        cd_drive_set(2);
        goto done;
    }
    if (file_exists(p = build_asset_path(3, 3))) {
        cd_drive_set(3);
        goto done;
    }
    p = 0;
done:
    return p;
}
