/* ==================================================================
 * src_reconstructed/game/misc/batch_05a470_05a690.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005a470@0005a470, FUN_0005a480@0005a480, FUN_0005a4c0@0005a4c0, FUN_0005a4d0@0005a4d0, FUN_0005a4f0@0005a4f0, FUN_0005a500@0005a500, FUN_0005a520@0005a520, FUN_0005a530@0005a530, FUN_0005a540@0005a540, FUN_0005a550@0005a550, FUN_0005a560@0005a560, FUN_0005a580@0005a580, FUN_0005a590@0005a590, FUN_0005a5a0@0005a5a0, FUN_0005a5c0@0005a5c0, FUN_0005a5d0@0005a5d0, FUN_0005a600@0005a600, FUN_0005a620@0005a620, FUN_0005a630@0005a630, FUN_0005a640@0005a640, FUN_0005a650@0005a650, FUN_0005a660@0005a660, FUN_0005a670@0005a670, FUN_0005a680@0005a680, FUN_0005a690@0005a690
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005a470 @ 0x0005a470  size=10 ---- */
void FUN_0005a470(void)

{
  object_consume('X');
  return;
}

/* ---- FUN_0005a480 @ 0x0005a480  size=54 ---- */
void FUN_0005a480(void)

{
  system_set_flag(0x16,1,'\0');
  system_mark_visited(0x16);
  planet_mark_explored(0xa4);
  queue_schedule_event(0x11ec0,0);
  return;
}

/* ---- FUN_0005a4c0 @ 0x0005a4c0  size=8 ---- */
void FUN_0005a4c0(void)

{
  DAT_000b491c = 1;
  return;
}

/* ---- FUN_0005a4d0 @ 0x0005a4d0  size=20 ---- */
void FUN_0005a4d0(void)

{
  planet_mark_explored(0x5c);
  planet_mark_explored(0x3c6);
  return;
}

/* ---- FUN_0005a4f0 @ 0x0005a4f0  size=10 ---- */
void FUN_0005a4f0(void)

{
  object_consume('M');
  return;
}

/* ---- FUN_0005a500 @ 0x0005a500  size=20 ---- */
void FUN_0005a500(void)

{
  object_consume('I');
  object_consume('<');
  return;
}

/* ---- FUN_0005a520 @ 0x0005a520  size=8 ---- */
void FUN_0005a520(void)

{
  DAT_000b491e = 1;
  return;
}

/* ---- FUN_0005a530 @ 0x0005a530  size=10 ---- */
void FUN_0005a530(void)

{
  object_consume(':');
  return;
}

/* ---- FUN_0005a540 @ 0x0005a540  size=8 ---- */
void FUN_0005a540(void)

{
  DAT_000b491d = 1;
  return;
}

/* ---- FUN_0005a550 @ 0x0005a550  size=8 ---- */
void FUN_0005a550(void)

{
  DAT_000b48f6 = 1;
  return;
}

/* ---- FUN_0005a560 @ 0x0005a560  size=17 ---- */
void FUN_0005a560(void)

{
  DAT_000b4949 = 1;
  object_consume('V');
  return;
}

/* ---- FUN_0005a580 @ 0x0005a580  size=8 ---- */
void FUN_0005a580(void)

{
  DAT_000b4948 = 1;
  return;
}

/* ---- FUN_0005a590 @ 0x0005a590  size=8 ---- */
void FUN_0005a590(void)

{
  DAT_000b494b = 1;
  return;
}

/* ---- FUN_0005a5a0 @ 0x0005a5a0  size=32 ---- */
undefined4 FUN_0005a5a0(void)

{
  undefined4 uVar1;
  
  DAT_000b494a = 1;
  uVar1 = queue_schedule_event(0x12780,0);
  return uVar1;
}

/* ---- FUN_0005a5c0 @ 0x0005a5c0  size=1 ---- */
void FUN_0005a5c0(void)

{
  return;
}

/* ---- FUN_0005a5d0 @ 0x0005a5d0  size=36 ---- */
void FUN_0005a5d0(void)

{
  int iVar1;
  
  DAT_000b4883 = 1;
  iVar1 = digsite_find_by_planet(0x53);
  digsite_set_flag((ushort)iVar1,1,'\x01');
  return;
}

/* ---- FUN_0005a600 @ 0x0005a600  size=28 ---- */
void FUN_0005a600(void)

{
  int iVar1;
  
  iVar1 = digsite_find_by_planet(0xdb);
  digsite_set_flag((ushort)iVar1,1,'\x01');
  return;
}

/* ---- FUN_0005a620 @ 0x0005a620  size=16 ---- */
undefined4 FUN_0005a620(undefined4 param_1)

{
  DAT_000b488c = 1;
  return param_1;
}

/* ---- FUN_0005a630 @ 0x0005a630  size=1 ---- */
void FUN_0005a630(void)

{
  return;
}

/* ---- FUN_0005a640 @ 0x0005a640  size=8 ---- */
void FUN_0005a640(void)

{
  DAT_000b48cc = 1;
  return;
}

/* ---- FUN_0005a650 @ 0x0005a650  size=10 ---- */
void FUN_0005a650(void)

{
  object_consume('c');
  return;
}

/* ---- FUN_0005a660 @ 0x0005a660  size=10 ---- */
void FUN_0005a660(void)

{
  object_consume('A');
  return;
}

/* ---- FUN_0005a670 @ 0x0005a670  size=10 ---- */
void FUN_0005a670(void)

{
  object_consume('O');
  return;
}

/* ---- FUN_0005a680 @ 0x0005a680  size=10 ---- */
void FUN_0005a680(void)

{
  object_consume('N');
  return;
}

/* ---- FUN_0005a690 @ 0x0005a690  size=8 ---- */
void FUN_0005a690(void)

{
  DAT_000b494e = 1;
  return;
}
