/* Finding the CD, SC3.EXE 0x61AA0-0x61BF0 (same module as system.c and cd.c).
   cd_find matches (rewrite round 24.11): every success path ends in `goto done` and the
   function has one `return p` (with `p = 0;` before `done:`) - with six `return p;`
   wcc386 merges the identical tails (cd_drive_set; return) that the original keeps
   apart. Tried before that: default inside the switch, `p = ...; if (file_exists(p))`,
   if/goto chains, a second variable for the fallback part, -oc/-oilr/-os/-ol/-4s flags.
   cd_spin_up: wcc386 merges the identical return paths that the original keeps apart
   (a jump to the shared epilogue); return; at the end, if/continue, else, while, an int
   function with bare returns - no change. cd_spin_up: break/continue/do/while/goto forms, an int
   result, other optimisation flags (-oa, -ol+, -os, -otn, -3r, -d1) do not keep the
   epilogue copy.
   Tried (near round, 24.11): int results (return 0 / r / i, missing final return), struct in an
   inner block, for(;;) with `if (++i >= 5) return`, switch on the result, a found flag - none
   keeps the inline epilogue copy (8 lines). */
#include <dos.h>

char *game_path_join(int dir, char *name);
char *build_asset_path(int dir, int n);
int  file_exists(char *path);
void cd_drive_set(int d);
extern char dat_0abc54[];

void cd_spin_up(void)
{
    struct find_t f;
    int i;

    for (i = 1; i < 5; i++)
        if (_dos_findfirst(game_path_join(3, dat_0abc54), _A_NORMAL, &f) == 0)
            return;
}
