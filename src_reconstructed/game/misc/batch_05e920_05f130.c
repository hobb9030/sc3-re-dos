/* ==================================================================
 * src_reconstructed/game/misc/batch_05e920_05f130.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005e920@0005e920, FUN_0005e930@0005e930, FUN_0005e940@0005e940, FUN_0005e9f0@0005e9f0, FUN_0005eb70@0005eb70, FUN_0005eb90@0005eb90, FUN_0005ebb0@0005ebb0, FUN_0005ebd0@0005ebd0, FUN_0005ebf0@0005ebf0, FUN_0005ec10@0005ec10, FUN_0005ec30@0005ec30, FUN_0005ec50@0005ec50, FUN_0005ec70@0005ec70, FUN_0005ec90@0005ec90, FUN_0005eca0@0005eca0, FUN_0005ecb0@0005ecb0, FUN_0005ecc0@0005ecc0, FUN_0005ecd0@0005ecd0, FUN_0005ee10@0005ee10, FUN_0005f040@0005f040, FUN_0005f070@0005f070, FUN_0005f0d0@0005f0d0, FUN_0005f0f0@0005f0f0, FUN_0005f100@0005f100, FUN_0005f130@0005f130
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005e920 @ 0x0005e920  size=15 ---- */
void FUN_0005e920(void)

{
  race_set_class('\x17','\0');
  return;
}

/* ---- FUN_0005e930 @ 0x0005e930  size=8 ---- */
void FUN_0005e930(void)

{
  DAT_000b4899 = 1;
  return;
}

/* ---- FUN_0005e940 @ 0x0005e940  size=10 ---- */
void FUN_0005e940(void)

{
  race_set_met('\x17');
  return;
}

/* ---- FUN_0005e9f0 @ 0x0005e9f0  size=330 ---- */
void FUN_0005e9f0(void)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  
  choice_set_selected(0x8469,0,'\x01');
  choice_set_selected(0x8469,1,'\x01');
  uVar2 = race_test_flag('\f',1);
  choice_set_selected(0x8469,2,(char)uVar2);
  uVar2 = race_test_flag('\f',1);
  choice_set_selected(0x8469,3,(char)uVar2);
  uVar3 = object_is_absent('^');
  if ((char)uVar3 != '\0') {
    uVar3 = race_is_met('\x18');
    if ((char)uVar3 == '\0') {
      cVar1 = '\x01';
      goto LAB_0005ea7a;
    }
  }
  cVar1 = '\0';
LAB_0005ea7a:
  choice_set_selected(0x8469,4,cVar1);
  choice_set_selected(0x846c,0,'\x01');
  choice_set_selected(0x846c,1,'\x01');
  choice_set_selected(0x846d,0,'\x01');
  choice_set_selected(0x846e,0,'\x01');
  choice_set_selected(0x8470,0,'\x01');
  choice_set_selected(0x8472,0,'\x01');
  choice_set_selected(0x8474,0,'\x01');
  choice_set_selected(0x8477,0,'\x01');
  choice_set_selected(0x8479,0,'\x01');
  choice_set_selected(0x8479,1,'\x01');
  return;
}

/* ---- FUN_0005eb70 @ 0x0005eb70  size=27 ---- */
void FUN_0005eb70(ushort param_1,ushort param_2)

{
  if (param_2 != 5) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005eb90 @ 0x0005eb90  size=27 ---- */
void FUN_0005eb90(ushort param_1,ushort param_2)

{
  if (param_2 < 2) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005ebb0 @ 0x0005ebb0  size=26 ---- */
void FUN_0005ebb0(ushort param_1,short param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,0,'\0');
  }
  return;
}

/* ---- FUN_0005ebd0 @ 0x0005ebd0  size=26 ---- */
void FUN_0005ebd0(ushort param_1,short param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,0,'\0');
  }
  return;
}

/* ---- FUN_0005ebf0 @ 0x0005ebf0  size=26 ---- */
void FUN_0005ebf0(ushort param_1,short param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,0,'\0');
  }
  return;
}

/* ---- FUN_0005ec10 @ 0x0005ec10  size=26 ---- */
void FUN_0005ec10(ushort param_1,short param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,0,'\0');
  }
  return;
}

/* ---- FUN_0005ec30 @ 0x0005ec30  size=26 ---- */
void FUN_0005ec30(ushort param_1,short param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,0,'\0');
  }
  return;
}

/* ---- FUN_0005ec50 @ 0x0005ec50  size=26 ---- */
void FUN_0005ec50(ushort param_1,short param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,0,'\0');
  }
  return;
}

/* ---- FUN_0005ec70 @ 0x0005ec70  size=27 ---- */
void FUN_0005ec70(ushort param_1,ushort param_2)

{
  if (param_2 < 2) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005ec90 @ 0x0005ec90  size=10 ---- */
void FUN_0005ec90(void)

{
  race_set_met('\x18');
  return;
}

/* ---- FUN_0005eca0 @ 0x0005eca0  size=6 ---- */
undefined4 FUN_0005eca0(void)

{
  return 0xffff;
}

/* ---- FUN_0005ecb0 @ 0x0005ecb0  size=8 ---- */
void FUN_0005ecb0(void)

{
  DAT_000b4920 = 1;
  return;
}

/* ---- FUN_0005ecc0 @ 0x0005ecc0  size=8 ---- */
void FUN_0005ecc0(void)

{
  DAT_000b4891 = 1;
  return;
}

/* ---- FUN_0005ecd0 @ 0x0005ecd0  size=8 ---- */
void FUN_0005ecd0(void)

{
  DAT_000b488d = 1;
  return;
}

/* ---- FUN_0005ee10 @ 0x0005ee10  size=503 ---- */
void FUN_0005ee10(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  
  choice_set_selected(0x8495,4,DAT_000b488d);
  uVar3 = object_is_absent('^');
  choice_set_selected(0x8495,5,(char)uVar3);
  bVar1 = object_test_flag('M',4);
  choice_set_selected(0x8495,2,!bVar1);
  choice_set_selected(0x849f,0,DAT_000b491c);
  uVar3 = object_is_absent('M');
  if ((char)uVar3 == '\0') {
LAB_0005eea6:
    cVar2 = '\0';
  }
  else {
    bVar1 = object_test_flag('M',0x40);
    if (bVar1) goto LAB_0005eea6;
    cVar2 = '\x01';
  }
  choice_set_selected(0x84a9,1,cVar2);
  uVar3 = object_is_absent('M');
  if ((char)uVar3 == '\0') {
LAB_0005eef3:
    cVar2 = '\0';
  }
  else {
    bVar1 = object_test_flag('M',0x40);
    if (!bVar1) goto LAB_0005eef3;
    bVar1 = object_test_flag('M',0x80);
    if (bVar1) goto LAB_0005eef3;
    cVar2 = '\x01';
  }
  choice_set_selected(0x84a9,2,cVar2);
  uVar3 = object_is_absent('M');
  if ((char)uVar3 == '\0') {
LAB_0005ef40:
    cVar2 = '\0';
  }
  else {
    bVar1 = object_test_flag('M',0x40);
    if (!bVar1) goto LAB_0005ef40;
    bVar1 = object_test_flag('M',0x80);
    if (bVar1) goto LAB_0005ef40;
    cVar2 = '\x01';
  }
  choice_set_selected(0x84a9,3,cVar2);
  uVar3 = object_is_absent('M');
  if ((char)uVar3 != '\0') {
    bVar1 = object_test_flag('M',0x80);
    if (bVar1) {
      cVar2 = '\x01';
      goto LAB_0005ef7c;
    }
  }
  cVar2 = '\0';
LAB_0005ef7c:
  choice_set_selected(0x84a9,4,cVar2);
  cVar2 = race_get_class('\x19');
  choice_set_selected(0x84a9,5,cVar2 != '\0');
  uVar3 = object_is_absent('^');
  choice_set_selected(0x84a9,6,(char)uVar3);
  choice_set_selected(0x84b6,0,'\x01');
  choice_set_selected(0x84b6,1,'\x01');
  choice_set_selected(0x84b6,2,'\x01');
  return;
}

/* ---- FUN_0005f040 @ 0x0005f040  size=34 ---- */
undefined4 FUN_0005f040(void)

{
  uint uVar1;
  
  uVar1 = system_test_flag(0x83,4);
  if ((char)uVar1 != '\0') {
    return 0x84b9;
  }
  return 0xb97;
}

/* ---- FUN_0005f070 @ 0x0005f070  size=85 ---- */
void FUN_0005f070(void)

{
  int iVar1;
  
  iVar1 = race_get_dialog_node('\x19');
  if ((short)iVar1 == 6) {
    iVar1 = 0x20d;
  }
  else {
    dialog_clip_play(0x206);
    dialog_clip_play(0x20d);
    iVar1 = 0x207;
  }
  dialog_clip_play(iVar1);
  iVar1 = race_get_dialog_node('\x19');
  iVar1 = dialog_portrait_index('\x19',(short)iVar1);
  dialog_draw_portrait((short)iVar1);
  return;
}

/* ---- FUN_0005f0d0 @ 0x0005f0d0  size=26 ---- */
void FUN_0005f0d0(void)

{
  DAT_000b4888 = 1;
  queue_schedule_event(0x11910,10);
  return;
}

/* ---- FUN_0005f0f0 @ 0x0005f0f0  size=8 ---- */
void FUN_0005f0f0(void)

{
  DAT_000b4921 = 1;
  return;
}

/* ---- FUN_0005f100 @ 0x0005f100  size=41 ---- */
void FUN_0005f100(ushort param_1,ushort param_2)

{
  if (param_2 < 2) {
    choice_set_selected(param_1,0,'\0');
    choice_set_selected(param_1,1,'\0');
  }
  return;
}

/* ---- FUN_0005f130 @ 0x0005f130  size=18 ---- */
void FUN_0005f130(void)

{
  colony_adjust_rate_all_race('\x19',-10);
  return;
}
