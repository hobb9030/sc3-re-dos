/* ==================================================================
 * src_reconstructed/game/misc/batch_05a6a0_05afd0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005a6a0@0005a6a0, FUN_0005a6d0@0005a6d0, FUN_0005a6e0@0005a6e0, FUN_0005a6f0@0005a6f0, FUN_0005a710@0005a710, FUN_0005a720@0005a720, FUN_0005a7a0@0005a7a0, FUN_0005a7b0@0005a7b0, FUN_0005a7e0@0005a7e0, FUN_0005a800@0005a800, FUN_0005a810@0005a810, FUN_0005a820@0005a820, FUN_0005a830@0005a830, FUN_0005a860@0005a860, FUN_0005a870@0005a870, FUN_0005a8a0@0005a8a0, FUN_0005aa20@0005aa20, FUN_0005ac00@0005ac00, FUN_0005acf0@0005acf0, FUN_0005ad10@0005ad10, FUN_0005aec0@0005aec0, FUN_0005aef0@0005aef0, FUN_0005af50@0005af50, FUN_0005af80@0005af80, FUN_0005afd0@0005afd0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005a6a0 @ 0x0005a6a0  size=34 ---- */
undefined4 FUN_0005a6a0(void)

{
  bool bVar1;
  
  bVar1 = object_test_flag('T',0x40);
  if (bVar1) {
    return 0x4ac;
  }
  return 0x4ae;
}

/* ---- FUN_0005a6d0 @ 0x0005a6d0  size=10 ---- */
void FUN_0005a6d0(void)

{
  race_set_met('\n');
  return;
}

/* ---- FUN_0005a6e0 @ 0x0005a6e0  size=16 ---- */
undefined * FUN_0005a6e0(void)

{
  uint uVar1;
  
  uVar1 = FUN_0006171c();
  return (&PTR_s_Keep_up_the_good_work__We_re_all_000dba6c)[uVar1 & 3];
}

/* ---- FUN_0005a6f0 @ 0x0005a6f0  size=30 ---- */
undefined4 FUN_0005a6f0(void)

{
  if ((DAT_000b4894 == '\0') && (DAT_000b4895 == '\0')) {
    return 0x496;
  }
  return 0x825f;
}

/* ---- FUN_0005a710 @ 0x0005a710  size=6 ---- */
undefined4 FUN_0005a710(void)

{
  return 0xda5;
}

/* ---- FUN_0005a720 @ 0x0005a720  size=69 ---- */
void FUN_0005a720(void)

{
  choice_set_selected(0x857f,2,DAT_000b4850 != 0x2d);
  choice_set_selected(0x8595,2,DAT_000b4860 != -1);
  return;
}

/* ---- FUN_0005a7a0 @ 0x0005a7a0  size=10 ---- */
void FUN_0005a7a0(void)

{
  DAT_000b4856 = 9;
  return;
}

/* ---- FUN_0005a7b0 @ 0x0005a7b0  size=37 ---- */
undefined1 * FUN_0005a7b0(void)

{
  undefined4 uVar1;
  
  uVar1 = cost_get();
  sprintf(&DAT_000e5750,"This colony owes %d resource units to the Hegemonic Crux, sir.",uVar1);
  return &DAT_000e5750;
}

/* ---- FUN_0005a7e0 @ 0x0005a7e0  size=10 ---- */
void FUN_0005a7e0(void)

{
  DAT_000b4856 = 0x14;
  return;
}

/* ---- FUN_0005a800 @ 0x0005a800  size=10 ---- */
void FUN_0005a800(void)

{
  DAT_000b4856 = 0x12;
  return;
}

/* ---- FUN_0005a810 @ 0x0005a810  size=6 ---- */
undefined1 * FUN_0005a810(void)

{
  return &DAT_000e5750;
}

/* ---- FUN_0005a820 @ 0x0005a820  size=8 ---- */
void FUN_0005a820(void)

{
  DAT_000b48ce = 1;
  return;
}

/* ---- FUN_0005a830 @ 0x0005a830  size=42 ---- */
void FUN_0005a830(void)

{
  system_set_flag(0x7a,1,'\0');
  system_mark_visited(0x7a);
  planet_mark_explored(0x3a9);
  return;
}

/* ---- FUN_0005a860 @ 0x0005a860  size=10 ---- */
void FUN_0005a860(void)

{
  object_consume('\\');
  return;
}

/* ---- FUN_0005a870 @ 0x0005a870  size=39 ---- */
undefined1 * FUN_0005a870(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = race_met_count();
  sprintf(&DAT_000e5750,
          "You don\'t have enough sentience to fill the silo. You\'ll need contributions from at least another %d races."
          ,0xd - iVar1);
  return &DAT_000e5750;
}

/* ---- FUN_0005a8a0 @ 0x0005a8a0  size=370 ---- */
undefined1 * FUN_0005a8a0(void)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  uint local_1c;
  
  iVar5 = 0;
  uVar4 = 0;
  do {
    uVar2 = race_test_flag((&DAT_000dba7c)[uVar4],1);
    if ((char)uVar2 == '\0') {
      iVar5 = iVar5 + 1;
      local_1c = uVar4;
    }
    uVar4 = uVar4 + 1;
  } while (uVar4 < 10);
  uVar4 = 0;
  pcVar6 = "We haven\'t yet found any evidence of the Supox, ";
  pcVar7 = &DAT_000e5750;
  for (iVar3 = 0xc; iVar3 != 0; iVar3 = iVar3 + -1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
    pcVar7 = pcVar7 + 4;
  }
  *pcVar7 = *pcVar6;
  do {
    uVar2 = race_test_flag((&DAT_000dba7c)[uVar4],1);
    if ((char)uVar2 == '\0') {
      if ((1 < iVar5) && (uVar4 == local_1c)) {
        if (iVar5 < 3) {
          pcVar6 = &DAT_000ab65c;
        }
        else {
          pcVar6 = "or ";
        }
        iVar3 = -1;
        pcVar7 = &DAT_000e5750;
        do {
          pcVar8 = pcVar7;
          if (iVar3 == 0) break;
          iVar3 = iVar3 + -1;
          pcVar8 = pcVar7 + 1;
          cVar1 = *pcVar7;
          pcVar7 = pcVar8;
        } while (cVar1 != '\0');
        pcVar8 = pcVar8 + -1;
        do {
          cVar1 = *pcVar6;
          *pcVar8 = cVar1;
          if (cVar1 == '\0') break;
          cVar1 = pcVar6[1];
          pcVar6 = pcVar6 + 2;
          pcVar8[1] = cVar1;
          pcVar8 = pcVar8 + 2;
        } while (cVar1 != '\0');
      }
      pcVar6 = (&PTR_s_Ariloulaleelay_000b35cc)[(char)(&DAT_000dba7c)[uVar4]];
      iVar3 = -1;
      pcVar7 = &DAT_000e5750;
      do {
        pcVar8 = pcVar7;
        if (iVar3 == 0) break;
        iVar3 = iVar3 + -1;
        pcVar8 = pcVar7 + 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar8;
      } while (cVar1 != '\0');
      pcVar8 = pcVar8 + -1;
      do {
        cVar1 = *pcVar6;
        *pcVar8 = cVar1;
        if (cVar1 == '\0') break;
        cVar1 = pcVar6[1];
        pcVar6 = pcVar6 + 2;
        pcVar8[1] = cVar1;
        pcVar8 = pcVar8 + 2;
      } while (cVar1 != '\0');
      if ((2 < iVar5) && ((int)uVar4 < (int)local_1c)) {
        pcVar7 = &DAT_000ab664;
        iVar3 = -1;
        pcVar6 = &DAT_000e5750;
        do {
          pcVar8 = pcVar6;
          if (iVar3 == 0) break;
          iVar3 = iVar3 + -1;
          pcVar8 = pcVar6 + 1;
          cVar1 = *pcVar6;
          pcVar6 = pcVar8;
        } while (cVar1 != '\0');
        pcVar8 = pcVar8 + -1;
        do {
          cVar1 = *pcVar7;
          *pcVar8 = cVar1;
          if (cVar1 == '\0') break;
          cVar1 = pcVar7[1];
          pcVar7 = pcVar7 + 2;
          pcVar8[1] = cVar1;
          pcVar8 = pcVar8 + 2;
        } while (cVar1 != '\0');
      }
    }
    uVar4 = uVar4 + 1;
  } while (uVar4 < 10);
  pcVar7 = " in the Kessarri Quadrant.";
  iVar5 = -1;
  pcVar6 = &DAT_000e5750;
  do {
    pcVar8 = pcVar6;
    if (iVar5 == 0) break;
    iVar5 = iVar5 + -1;
    pcVar8 = pcVar6 + 1;
    cVar1 = *pcVar6;
    pcVar6 = pcVar8;
  } while (cVar1 != '\0');
  pcVar8 = pcVar8 + -1;
  do {
    cVar1 = *pcVar7;
    *pcVar8 = cVar1;
    if (cVar1 == '\0') break;
    cVar1 = pcVar7[1];
    pcVar7 = pcVar7 + 2;
    pcVar8[1] = cVar1;
    pcVar8 = pcVar8 + 2;
  } while (cVar1 != '\0');
  return &DAT_000e5750;
}

/* ---- FUN_0005aa20 @ 0x0005aa20  size=472 ---- */
undefined4 FUN_0005aa20(void)

{
  char cVar1;
  bool bVar2;
  uint uVar3;
  undefined4 uVar4;
  
  cVar1 = FUN_000104e0();
  if (cVar1 == '\0') {
    uVar3 = race_test_flag('\n',1);
    if ((char)uVar3 == '\0') {
      return 0xd2f;
    }
    uVar3 = race_test_flag('\x16',1);
    if ((char)uVar3 == '\0') {
      return 0xd30;
    }
    uVar3 = race_test_flag('\x17',1);
    if ((char)uVar3 == '\0') {
      return 0xd34;
    }
    uVar3 = race_test_flag('\x1a',1);
    if ((char)uVar3 == '\0') {
      return 0xd31;
    }
    uVar3 = race_test_flag('\x0f',1);
    if ((char)uVar3 == '\0') {
      return 0xd35;
    }
    uVar3 = race_test_flag('\x13',1);
    if ((char)uVar3 == '\0') {
      return 0xd32;
    }
    uVar3 = race_test_flag('\x19',1);
    if ((char)uVar3 == '\0') {
      return 0xd37;
    }
    uVar3 = race_test_flag('\x18',1);
    if ((char)uVar3 == '\0') {
      return 0xd33;
    }
    uVar3 = race_test_flag('\x01',1);
    if ((char)uVar3 == '\0') {
      return 0xd36;
    }
  }
  else {
    uVar3 = queue_is_scheduled(0x10c50);
    if ((char)uVar3 != '\0') {
      return 0xd2e;
    }
    uVar3 = system_test_flag(0x5e,0x80);
    if (((char)uVar3 != '\0') && (DAT_000b4893 == '\0')) {
      return 0xd38;
    }
    if (DAT_000b48ae == '\0') {
      uVar4 = object_is_absent(';');
      if ((char)uVar4 != '\0') {
        return 0xd3a;
      }
    }
    uVar3 = system_test_flag(0x2d,0x80);
    if ((char)uVar3 == '\0') {
      uVar3 = race_test_flag('\x16',2);
      if (((char)uVar3 != '\0') && (DAT_000b490e == '\0')) {
        return 0xd3c;
      }
      cVar1 = race_get_class('\x16');
      if (cVar1 == '\x02') {
        bVar2 = choice_is_asked(0xa0b,0);
        if (!bVar2) {
          return 0xd3d;
        }
      }
    }
    else {
      if (DAT_000b4894 == '\0') {
        return 0xd3b;
      }
      bVar2 = choice_is_asked(0x77a,0);
      if (!bVar2) {
        return 0xd39;
      }
    }
  }
  return 0xffff;
}

/* ---- FUN_0005ac00 @ 0x0005ac00  size=236 ---- */
undefined4 FUN_0005ac00(void)

{
  bool bVar1;
  uint uVar2;
  
  if (DAT_000b491d != '\0') {
    bVar1 = choice_is_asked(0x8450,5);
    if (!bVar1) {
      bVar1 = choice_is_asked(0xd48,0);
      if (!bVar1) {
        return 0xd48;
      }
    }
  }
  uVar2 = race_test_flag('\x18',2);
  if ((char)uVar2 != '\0') {
    return 0xd4e;
  }
  bVar1 = choice_is_asked(0x33,0);
  if (bVar1) {
    uVar2 = race_test_flag('\x06',1);
    if ((char)uVar2 == '\0') {
      return 0xd4f;
    }
  }
  uVar2 = system_test_flag(0x75,0x80);
  if (((char)uVar2 != '\0') && (DAT_000b4895 == '\0')) {
    return 0xd50;
  }
  if (DAT_000b48f3 != '\0') {
    bVar1 = choice_is_asked(0x8450,4);
    if (!bVar1) {
      return 0xd51;
    }
  }
  bVar1 = choice_is_asked(0x4d5,0);
  if (bVar1) {
    bVar1 = choice_is_asked(0x8e9,0);
    if (!bVar1) {
      return 0xd88;
    }
  }
  return 0xffff;
}

/* ---- FUN_0005acf0 @ 0x0005acf0  size=24 ---- */
undefined1 FUN_0005acf0(void)

{
  if ((DAT_000b4888 != '\0') && (DAT_000b4887 == '\0')) {
    return 1;
  }
  return 0;
}

/* ---- FUN_0005ad10 @ 0x0005ad10  size=423 ---- */
undefined4 FUN_0005ad10(void)

{
  bool bVar1;
  undefined4 uVar2;
  
  bVar1 = choice_is_asked(0x42,0);
  if ((bVar1) && (bVar1 = choice_is_asked(0x83b4,3), !bVar1)) {
    return 0xd3e;
  }
  bVar1 = object_test_flag('M',4);
  if (!bVar1) {
    if (DAT_000b4925 == '\0') {
      return 0xffff;
    }
    return 0xd3f;
  }
  bVar1 = object_test_flag('M',0x40);
  if (bVar1) {
    if (DAT_000b4887 != '\0') {
      return 0xffff;
    }
    bVar1 = choice_is_asked(0x84a9,2);
    if ((!bVar1) && (bVar1 = choice_is_asked(0x84a9,3), !bVar1)) {
      return 0xd46;
    }
    bVar1 = choice_is_asked(0x84a9,2);
    if (((bVar1) || (bVar1 = choice_is_asked(0x84a9,3), bVar1)) &&
       (bVar1 = choice_is_asked(0xd47,0), !bVar1)) {
      return 0xd47;
    }
    uVar2 = object_is_absent('M');
    if (((char)uVar2 != '\0') && (bVar1 = object_test_flag('M',0x80), bVar1)) {
      return 0xd46;
    }
    return 0xffff;
  }
  bVar1 = choice_is_asked(0x84a9,1);
  if ((!bVar1) && (DAT_000b4903 == '\0')) {
    return 0xd40;
  }
  if ((DAT_000b4903 == '\0') && (bVar1 = choice_is_asked(0x8d5,0), !bVar1)) {
    return 0xd41;
  }
  bVar1 = object_test_flag('`',4);
  if (!bVar1) {
    return 0xd42;
  }
  bVar1 = object_test_flag('b',4);
  if (bVar1) {
    bVar1 = object_test_flag('a',4);
    if (bVar1) {
      return 0xd45;
    }
    return 0xd44;
  }
  return 0xd43;
}

/* ---- FUN_0005aec0 @ 0x0005aec0  size=34 ---- */
undefined4 FUN_0005aec0(void)

{
  bool bVar1;
  uint in_EAX;
  undefined3 extraout_var;
  
  if (DAT_000b491e != '\0') {
    bVar1 = choice_is_asked(0x6aa,0);
    in_EAX = CONCAT31(extraout_var,bVar1);
    if (!bVar1) {
      return CONCAT31(extraout_var,1);
    }
  }
  return in_EAX & 0xffffff00;
}

/* ---- FUN_0005aef0 @ 0x0005aef0  size=93 ---- */
undefined4 FUN_0005aef0(void)

{
  bool bVar1;
  
  bVar1 = choice_is_asked(0x6a9,0);
  if (!bVar1) {
    return 0xd49;
  }
  bVar1 = choice_is_asked(0x6ab,0);
  if (!bVar1) {
    return 0xd4a;
  }
  bVar1 = choice_is_asked(0x6aa,0);
  if (!bVar1) {
    bVar1 = choice_is_asked(0xd4b,0);
    if (!bVar1) {
      return 0xd4b;
    }
  }
  return 0xffff;
}

/* ---- FUN_0005af50 @ 0x0005af50  size=34 ---- */
undefined4 FUN_0005af50(void)

{
  bool bVar1;
  uint in_EAX;
  undefined3 extraout_var;
  
  if (DAT_000b48ac != '\0') {
    bVar1 = choice_is_asked(0x4b2,0);
    in_EAX = CONCAT31(extraout_var,bVar1);
    if (!bVar1) {
      return CONCAT31(extraout_var,1);
    }
  }
  return in_EAX & 0xffffff00;
}

/* ---- FUN_0005af80 @ 0x0005af80  size=77 ---- */
undefined4 FUN_0005af80(void)

{
  bool bVar1;
  undefined4 uVar2;
  
  uVar2 = object_is_absent('T');
  if (((char)uVar2 != '\0') && (DAT_000b489a != '\0')) {
    return 0xd4c;
  }
  bVar1 = choice_is_asked(0xb3,0);
  if (bVar1) {
    bVar1 = choice_is_asked(0x4b2,0);
    if (!bVar1) {
      return 0xd4d;
    }
  }
  return 0xffff;
}

/* ---- FUN_0005afd0 @ 0x0005afd0  size=34 ---- */
undefined4 FUN_0005afd0(void)

{
  bool bVar1;
  uint3 extraout_var;
  
  bVar1 = choice_is_asked(0xd0f,0);
  if ((bVar1) && (DAT_000b4900 == '\0')) {
    return CONCAT31(extraout_var,1);
  }
  return (uint)extraout_var << 8;
}
