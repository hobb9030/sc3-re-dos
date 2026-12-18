/* ==================================================================
 * src_reconstructed/game/misc/batch_05dc50_05e370.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005dc50@0005dc50, FUN_0005dd20@0005dd20, FUN_0005dd90@0005dd90, FUN_0005dda0@0005dda0, FUN_0005ddc0@0005ddc0, FUN_0005dde0@0005dde0, FUN_0005ddf0@0005ddf0, FUN_0005de10@0005de10, FUN_0005de20@0005de20, FUN_0005de30@0005de30, FUN_0005de50@0005de50, FUN_0005dea0@0005dea0, FUN_0005dec0@0005dec0, FUN_0005df10@0005df10, FUN_0005df70@0005df70, FUN_0005df90@0005df90, FUN_0005dfb0@0005dfb0, FUN_0005dfc0@0005dfc0, FUN_0005dfe0@0005dfe0, FUN_0005e000@0005e000, FUN_0005e010@0005e010, FUN_0005e030@0005e030, FUN_0005e1c0@0005e1c0, FUN_0005e320@0005e320, FUN_0005e370@0005e370
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005dc50 @ 0x0005dc50  size=31 ---- */
undefined4 FUN_0005dc50(void)

{
  bool bVar1;
  
  bVar1 = choice_is_asked(0x8db,0);
  if (bVar1) {
    return 0x898;
  }
  return 0x8db;
}

/* ---- FUN_0005dd20 @ 0x0005dd20  size=58 ---- */
void FUN_0005dd20(void)

{
  char cVar1;
  undefined4 uVar2;
  
  uVar2 = object_is_absent('^');
  if ((char)uVar2 != '\0') {
    uVar2 = race_is_met('\x14');
    if ((char)uVar2 == '\0') {
      cVar1 = '\x01';
      goto LAB_0005dd44;
    }
  }
  cVar1 = '\0';
LAB_0005dd44:
  choice_set_selected(0x8422,1,cVar1);
  return;
}

/* ---- FUN_0005dd90 @ 0x0005dd90  size=14 ---- */
void FUN_0005dd90(void)

{
  DAT_000b4856 = 0xd;
  dialog_end_game_over();
  return;
}

/* ---- FUN_0005dda0 @ 0x0005dda0  size=27 ---- */
void FUN_0005dda0(ushort param_1,short param_2)

{
  if (param_2 == 6) {
    choice_set_selected(param_1,6,'\0');
  }
  return;
}

/* ---- FUN_0005ddc0 @ 0x0005ddc0  size=27 ---- */
void FUN_0005ddc0(ushort param_1,short param_2)

{
  if (param_2 == 1) {
    choice_set_selected(param_1,1,'\0');
  }
  return;
}

/* ---- FUN_0005dde0 @ 0x0005dde0  size=10 ---- */
void FUN_0005dde0(void)

{
  DAT_000b4856 = 0xc;
  return;
}

/* ---- FUN_0005ddf0 @ 0x0005ddf0  size=27 ---- */
void FUN_0005ddf0(ushort param_1,short param_2)

{
  if (param_2 == 1) {
    choice_set_selected(param_1,1,'\0');
  }
  return;
}

/* ---- FUN_0005de10 @ 0x0005de10  size=10 ---- */
void FUN_0005de10(void)

{
  race_set_met('\x14');
  return;
}

/* ---- FUN_0005de20 @ 0x0005de20  size=8 ---- */
void FUN_0005de20(void)

{
  DAT_000b4909 = 1;
  return;
}

/* ---- FUN_0005de30 @ 0x0005de30  size=8 ---- */
void FUN_0005de30(void)

{
  DAT_000b4908 = 1;
  return;
}

/* ---- FUN_0005de50 @ 0x0005de50  size=28 ---- */
void FUN_0005de50(void)

{
  choice_set_selected(0x8339,4,DAT_000b488c);
  return;
}

/* ---- FUN_0005dea0 @ 0x0005dea0  size=21 ---- */
int FUN_0005dea0(void)

{
  return (DAT_000b492b == '\0') + 0x75d;
}

/* ---- FUN_0005dec0 @ 0x0005dec0  size=74 ---- */
void FUN_0005dec0(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = 1;
  }
  else {
    if (param_2 != 1) {
      return;
    }
    uVar1 = 3;
  }
  choice_set_selected(param_1,uVar1,'\x01');
  choice_set_selected(param_1,param_2,'\0');
  return;
}

/* ---- FUN_0005df10 @ 0x0005df10  size=96 ---- */
undefined4 FUN_0005df10(undefined4 param_1,ushort param_2)

{
  undefined4 uVar1;
  int iVar2;
  ushort local_14;
  
  iVar2 = 0;
  uVar1 = param_1;
  do {
    if (param_2 == *(ushort *)((int)&DAT_000dbba8 + iVar2)) {
      local_14 = (ushort)param_1;
      uVar1 = choice_set_selected(local_14,param_2,'\0');
      if (*(ushort *)((int)&DAT_000dbbaa + iVar2) != 0xffff) {
        uVar1 = choice_set_selected(local_14,*(ushort *)((int)&DAT_000dbbaa + iVar2),'\x01');
      }
    }
    iVar2 = iVar2 + 4;
  } while (iVar2 != 0x40);
  return uVar1;
}

/* ---- FUN_0005df70 @ 0x0005df70  size=26 ---- */
void FUN_0005df70(short param_1,ushort param_2)

{
  if (param_1 == 0) {
    choice_set_selected(0,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005df90 @ 0x0005df90  size=26 ---- */
void FUN_0005df90(short param_1,ushort param_2)

{
  if (param_1 == 0) {
    choice_set_selected(0,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005dfb0 @ 0x0005dfb0  size=10 ---- */
void FUN_0005dfb0(void)

{
  DAT_000b4856 = 2;
  return;
}

/* ---- FUN_0005dfc0 @ 0x0005dfc0  size=21 ---- */
undefined4 FUN_0005dfc0(void)

{
  uint uVar1;
  
  uVar1 = FUN_00028f10();
  if ((char)uVar1 != '\0') {
    return 0x6f1;
  }
  return 0x6f3;
}

/* ---- FUN_0005dfe0 @ 0x0005dfe0  size=32 ---- */
undefined4 FUN_0005dfe0(void)

{
  undefined4 uVar1;
  
  uVar1 = object_set_flag('X',0x40,'\x01');
  return uVar1;
}

/* ---- FUN_0005e000 @ 0x0005e000  size=1 ---- */
void FUN_0005e000(void)

{
  return;
}

/* ---- FUN_0005e010 @ 0x0005e010  size=32 ---- */
void FUN_0005e010(void)

{
  object_consume(']');
  race_set_flag('\x10',1,'\x01');
  return;
}

/* ---- FUN_0005e030 @ 0x0005e030  size=10 ---- */
void FUN_0005e030(void)

{
  object_consume('Z');
  return;
}

/* ---- FUN_0005e1c0 @ 0x0005e1c0  size=290 ---- */
void FUN_0005e1c0(void)

{
  char cVar1;
  bool bVar2;
  undefined4 uVar3;
  
  choice_set_selected(0x8428,0,'\x01');
  choice_set_selected(0x8428,1,'\x01');
  choice_set_selected(0x8428,2,'\x01');
  choice_set_selected(0x8428,3,'\x01');
  choice_set_selected(0x8428,4,'\x01');
  choice_set_selected(0x8428,5,DAT_000b488d);
  uVar3 = object_is_absent('^');
  if ((char)uVar3 == '\0') {
LAB_0005e257:
    cVar1 = '\0';
  }
  else {
    cVar1 = race_get_class('\x16');
    if (cVar1 != '\0') goto LAB_0005e257;
    cVar1 = '\x01';
  }
  choice_set_selected(0x8428,6,cVar1);
  choice_set_selected(0x843f,3,DAT_000b490c);
  if (DAT_000b4903 == '\0') {
    bVar2 = choice_is_asked(0x8d5,0);
    if (!bVar2) goto LAB_0005e29e;
  }
  bVar2 = true;
LAB_0005e29e:
  choice_set_selected(0x8440,1,bVar2);
  choice_set_selected(0x8440,2,DAT_000b48d1);
  choice_set_selected(0x8440,3,DAT_000b48a0);
  return;
}

/* ---- FUN_0005e320 @ 0x0005e320  size=65 ---- */
void FUN_0005e320(void)

{
  int iVar1;
  
  iVar1 = race_get_dialog_node('\x16');
  if ((short)iVar1 == 3) {
    iVar1 = 0x1d0;
  }
  else {
    iVar1 = 0x1ce;
  }
  dialog_clip_play(iVar1);
  iVar1 = race_get_dialog_node('\x16');
  iVar1 = dialog_portrait_index('\x16',(short)iVar1);
  dialog_draw_portrait((short)iVar1);
  return;
}

/* ---- FUN_0005e370 @ 0x0005e370  size=65 ---- */
void FUN_0005e370(void)

{
  int iVar1;
  
  iVar1 = race_get_dialog_node('\x16');
  if ((short)iVar1 == 3) {
    iVar1 = 0x1d2;
  }
  else {
    iVar1 = 0x1cf;
  }
  dialog_clip_play(iVar1);
  iVar1 = race_get_dialog_node('\x16');
  iVar1 = dialog_portrait_index('\x16',(short)iVar1);
  dialog_draw_portrait((short)iVar1);
  return;
}
