/* ==================================================================
 * src_reconstructed/game/misc/batch_05bd00_05c390.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005bd00@0005bd00, FUN_0005bd20@0005bd20, FUN_0005bd70@0005bd70, FUN_0005bed0@0005bed0, FUN_0005c0d0@0005c0d0, FUN_0005c0e0@0005c0e0, FUN_0005c0f0@0005c0f0, FUN_0005c100@0005c100, FUN_0005c110@0005c110, FUN_0005c140@0005c140, FUN_0005c160@0005c160, FUN_0005c190@0005c190, FUN_0005c1f0@0005c1f0, FUN_0005c210@0005c210, FUN_0005c220@0005c220, FUN_0005c250@0005c250, FUN_0005c2a0@0005c2a0, FUN_0005c2c0@0005c2c0, FUN_0005c2f0@0005c2f0, FUN_0005c300@0005c300, FUN_0005c310@0005c310, FUN_0005c320@0005c320, FUN_0005c360@0005c360, FUN_0005c380@0005c380, FUN_0005c390@0005c390
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005bd00 @ 0x0005bd00  size=26 ---- */
undefined * FUN_0005bd00(void)

{
  uint uVar1;
  
  uVar1 = FUN_0006171c();
  return (&PTR_s_Am_I_doing_something_wrong_here__000ab20f_1_000dbb34)[uVar1 % 0xf];
}

/* ---- FUN_0005bd20 @ 0x0005bd20  size=26 ---- */
undefined * FUN_0005bd20(void)

{
  uint uVar1;
  
  uVar1 = FUN_0006171c();
  return (&PTR_s_So_long__ICOM__000ab495_3_000dbb70)[uVar1 % 0xc];
}

/* ---- FUN_0005bd70 @ 0x0005bd70  size=86 ---- */
void FUN_0005bd70(void)

{
  char cVar1;
  uint uVar2;
  
  choice_set_selected(0x8278,6,DAT_000b4920);
  uVar2 = race_test_flag('\f',1);
  if ((char)uVar2 != '\0') {
    cVar1 = race_get_class('\f');
    if (cVar1 == '\x02') {
      cVar1 = '\x01';
      goto LAB_0005bdb0;
    }
  }
  cVar1 = '\0';
LAB_0005bdb0:
  choice_set_selected(0x8278,7,cVar1);
  return;
}

/* ---- FUN_0005bed0 @ 0x0005bed0  size=456 ---- */
void FUN_0005bed0(void)

{
  bool bVar1;
  char cVar2;
  
  bVar1 = choice_is_asked(0x8279,3);
  if (bVar1) {
LAB_0005bef9:
    cVar2 = '\0';
  }
  else {
    bVar1 = choice_is_asked(0x572,0);
    if (!bVar1) goto LAB_0005bef9;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8279,3,cVar2);
  bVar1 = choice_is_asked(0x8279,4);
  if (!bVar1) {
    bVar1 = choice_is_asked(0x573,0);
    if (bVar1) {
      cVar2 = '\x01';
      goto LAB_0005bf37;
    }
  }
  cVar2 = '\0';
LAB_0005bf37:
  choice_set_selected(0x8279,4,cVar2);
  choice_set_selected(0x829c,1,DAT_000b4880);
  bVar1 = choice_is_asked(0x827a,2);
  choice_set_selected(0x827a,2,!bVar1);
  choice_set_selected(0x828e,4,DAT_000b488d);
  choice_set_selected(0x828f,0,'\x01');
  choice_set_selected(0x828f,1,'\x01');
  choice_set_selected(0x828f,2,'\x01');
  choice_set_selected(0x828f,3,'\x01');
  choice_set_selected(0x828f,4,'\x01');
  choice_set_selected(0x82c4,1,DAT_000b48dc);
  bVar1 = choice_is_asked(0x82c4,2);
  if ((bVar1) || (DAT_000b48b0 == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x82c4,2,cVar2);
  bVar1 = choice_is_asked(0x82c4,3);
  if ((bVar1) || (DAT_000b489c == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x82c4,3,cVar2);
  choice_set_selected(0x82c4,4,DAT_000b4909);
  return;
}

/* ---- FUN_0005c0d0 @ 0x0005c0d0  size=15 ---- */
void FUN_0005c0d0(void)

{
  DAT_000b488a = 1;
  DAT_000b488b = 1;
  return;
}

/* ---- FUN_0005c0e0 @ 0x0005c0e0  size=15 ---- */
void FUN_0005c0e0(void)

{
  DAT_000b48d8 = 2;
  dialog_end_and_fight();
  return;
}

/* ---- FUN_0005c0f0 @ 0x0005c0f0  size=15 ---- */
void FUN_0005c0f0(void)

{
  DAT_000b48d8 = 3;
  dialog_end_and_fight();
  return;
}

/* ---- FUN_0005c100 @ 0x0005c100  size=11 ---- */
void FUN_0005c100(void)

{
  DAT_000b48d8 = 1;
  return;
}

/* ---- FUN_0005c110 @ 0x0005c110  size=35 ---- */
void FUN_0005c110(ushort param_1,ushort param_2)

{
  if ((param_2 < 2) || ((2 < param_2 && (param_2 != 4)))) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005c140 @ 0x0005c140  size=27 ---- */
void FUN_0005c140(ushort param_1,short param_2)

{
  if (param_2 == 2) {
    choice_set_selected(param_1,2,'\0');
  }
  return;
}

/* ---- FUN_0005c160 @ 0x0005c160  size=48 ---- */
undefined4 FUN_0005c160(void)

{
  if (DAT_000b48d8 < 2) {
    if (DAT_000b48d8 == 1) {
      return 0x587;
    }
  }
  else {
    if (DAT_000b48d8 < 3) {
      return 0x588;
    }
    if (DAT_000b48d8 == 3) {
      return 0x58e;
    }
  }
  return 0xffff;
}

/* ---- FUN_0005c190 @ 0x0005c190  size=88 ---- */
void FUN_0005c190(ushort param_1,ushort param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,1,'\x01');
  }
  else if (1 < param_2) {
    if (param_2 != 2) {
      return;
    }
    goto LAB_0005c1d3;
  }
  choice_set_selected(param_1,2,'\x01');
LAB_0005c1d3:
  choice_set_selected(param_1,param_2,'\0');
  return;
}

/* ---- FUN_0005c1f0 @ 0x0005c1f0  size=32 ---- */
undefined4 FUN_0005c1f0(undefined4 param_1,ushort param_2)

{
  if (param_2 != 5) {
    param_1 = choice_set_selected((ushort)param_1,param_2,'\0');
  }
  return param_1;
}

/* ---- FUN_0005c210 @ 0x0005c210  size=1 ---- */
void FUN_0005c210(void)

{
  return;
}

/* ---- FUN_0005c220 @ 0x0005c220  size=48 ---- */
void FUN_0005c220(ushort param_1,short param_2)

{
  if (param_2 == 3) {
    choice_set_selected(param_1,3,'\0');
    choice_set_selected(param_1,4,'\x01');
  }
  return;
}

/* ---- FUN_0005c250 @ 0x0005c250  size=80 ---- */
void FUN_0005c250(ushort param_1,ushort param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,1,'\x01');
  }
  else if (param_2 != 1) {
    return;
  }
  choice_set_selected(param_1,2,'\x01');
  choice_set_selected(param_1,param_2,'\0');
  return;
}

/* ---- FUN_0005c2a0 @ 0x0005c2a0  size=20 ---- */
void FUN_0005c2a0(void)

{
  queue_schedule_event(0x10ff0,0);
  dialog_end();
  return;
}

/* ---- FUN_0005c2c0 @ 0x0005c2c0  size=35 ---- */
undefined4 FUN_0005c2c0(void)

{
  if ((DAT_000b4850 != 0x2e) && (DAT_000b4850 != 0x83)) {
    return 0x5ea;
  }
  return 0x5e9;
}

/* ---- FUN_0005c2f0 @ 0x0005c2f0  size=8 ---- */
void FUN_0005c2f0(void)

{
  DAT_000b48dc = 1;
  return;
}

/* ---- FUN_0005c300 @ 0x0005c300  size=8 ---- */
void FUN_0005c300(void)

{
  DAT_000b48b0 = 1;
  return;
}

/* ---- FUN_0005c310 @ 0x0005c310  size=8 ---- */
void FUN_0005c310(void)

{
  DAT_000b489d = 1;
  return;
}

/* ---- FUN_0005c320 @ 0x0005c320  size=64 ---- */
void FUN_0005c320(ushort param_1,ushort param_2)

{
  if (2 < param_2) {
    if (param_2 < 4) {
      choice_set_selected(param_1,5,'\x01');
    }
    else if (param_2 == 5) {
      return;
    }
  }
  choice_set_selected(param_1,param_2,'\0');
  return;
}

/* ---- FUN_0005c360 @ 0x0005c360  size=22 ---- */
void FUN_0005c360(void)

{
  int iVar1;
  
  iVar1 = encounter_get_fleet();
  fleet_set_flag(iVar1,0x200,'\0');
  return;
}

/* ---- FUN_0005c380 @ 0x0005c380  size=15 ---- */
void FUN_0005c380(void)

{
  race_set_class('\r','\0');
  return;
}

/* ---- FUN_0005c390 @ 0x0005c390  size=12 ---- */
void FUN_0005c390(void)

{
  DAT_000b48ad = 1;
  FUN_000127a0();
  return;
}
