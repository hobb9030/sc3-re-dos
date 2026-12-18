/* ==================================================================
 * src_reconstructed/game/misc/batch_0117b0_011f50.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_000117b0@000117b0, FUN_00011840@00011840, FUN_00011870@00011870, FUN_00011890@00011890, FUN_000118f0@000118f0, FUN_00011910@00011910, FUN_00011960@00011960, FUN_000119a0@000119a0, FUN_000119c0@000119c0, FUN_00011a00@00011a00, FUN_00011a30@00011a30, FUN_00011aa0@00011aa0, FUN_00011ad0@00011ad0, FUN_00011b80@00011b80, FUN_00011bc0@00011bc0, FUN_00011d40@00011d40, FUN_00011e50@00011e50, FUN_00011e70@00011e70, FUN_00011e80@00011e80, FUN_00011ea0@00011ea0, FUN_00011ec0@00011ec0, FUN_00011ee0@00011ee0, FUN_00011f00@00011f00, FUN_00011f20@00011f20, FUN_00011f50@00011f50
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_000117b0 @ 0x000117b0  size=133 ---- */
undefined4 FUN_000117b0(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 unaff_EBX;
  
  if (DAT_000b4852 != 0x220) {
    return 0;
  }
  interface_push(param_1);
  FUN_00013cb0();
  set_viewport(0,0x50);
  show_message_by_id(0x398);
  FUN_00013cf0();
  race_dialog_start('\a',0x6ab,unaff_EBX);
  interface_pop();
  cVar1 = race_get_class('\x0f');
  if (cVar1 == '\x02') {
    cVar1 = race_get_class('\a');
    if (cVar1 != '\0') {
      return 0;
    }
  }
  fleet_add_ship(0,7,-1);
  return 0xffffffff;
}

/* ---- FUN_00011840 @ 0x00011840  size=38 ---- */
undefined4 FUN_00011840(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd11,param_3);
  queue_schedule_event(0x11870,1);
  return 0xffffffff;
}

/* ---- FUN_00011870 @ 0x00011870  size=23 ---- */
undefined4 FUN_00011870(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x49e,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011890 @ 0x00011890  size=81 ---- */
undefined4 FUN_00011890(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 unaff_EBX;
  
  uVar1 = race_test_flag('\x19',1);
  if ((char)uVar1 != '\0') {
    race_dialog_start('\v',0xd0b,unaff_EBX);
  }
  race_set_flag('\x19',2,'\x01');
  colony_set_rate_all_race('\x19',0,0x46);
  return 0xffffffff;
}

/* ---- FUN_000118f0 @ 0x000118f0  size=23 ---- */
undefined4 FUN_000118f0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x4a8,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011910 @ 0x00011910  size=65 ---- */
undefined4 FUN_00011910(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  bool bVar1;
  uint uVar2;
  
  uVar2 = fleet_hostile_present();
  if ((char)uVar2 != '\0') {
    return 0;
  }
  bVar1 = choice_is_asked(0x8c1,0);
  if (!bVar1) {
    bVar1 = choice_is_asked(0xda9,0);
    if (!bVar1) {
      race_dialog_start('\0',0x42,param_3);
    }
  }
  return 0xffffffff;
}

/* ---- FUN_00011960 @ 0x00011960  size=63 ---- */
void FUN_00011960(void)

{
  int iVar1;
  
  iVar1 = fleet_create(0x166,1);
  fleet_add_ship(iVar1,0x1a,-1);
  fleet_add_ship(iVar1,0x1a,-1);
  DAT_000b4925 = 1;
  return;
}

/* ---- FUN_000119a0 @ 0x000119a0  size=23 ---- */
undefined4 FUN_000119a0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xda9,param_3);
  return 0xffffffff;
}

/* ---- FUN_000119c0 @ 0x000119c0  size=51 ---- */
undefined4 FUN_000119c0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\n',0x497,param_3);
  queue_schedule_event(0x11a00,0x1e);
  return 0xffffffff;
}

/* ---- FUN_00011a00 @ 0x00011a00  size=36 ---- */
undefined4 FUN_00011a00(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\n',0x4a1,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011a30 @ 0x00011a30  size=103 ---- */
int FUN_00011a30(void)

{
  short *psVar1;
  uint uVar2;
  short sVar3;
  
  sVar3 = 0;
  while( true ) {
    psVar1 = colony_find(sVar3);
    if (((psVar1 != (short *)0x0) && (*(char *)((int)psVar1 + 9) == '\x18')) && (*psVar1 != 0x398))
    break;
    sVar3 = sVar3 + 1;
    if (0x403 < sVar3) {
LAB_00011a80:
      uVar2 = FUN_0006171c();
      return (int)uVar2 % 0x14 + 1;
    }
  }
  colony_set_race(sVar3,0xc);
  colony_reset_priority(sVar3,2);
  race_dialog_start('\v',0xd15,(int)sVar3);
  goto LAB_00011a80;
}

/* ---- FUN_00011aa0 @ 0x00011aa0  size=33 ---- */
undefined4 FUN_00011aa0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\0',0x33,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011ad0 @ 0x00011ad0  size=166 ---- */
undefined4 FUN_00011ad0(void)

{
  int iVar1;
  
  iVar1 = fleet_create(0x86,2);
  fleet_add_ship(iVar1,4,-1);
  fleet_add_ship(iVar1,4,-1);
  fleet_add_ship(iVar1,4,-1);
  fleet_add_ship(iVar1,4,-1);
  fleet_add_ship(iVar1,4,-1);
  fleet_add_ship(iVar1,4,-1);
  fleet_set_handlers(iVar1,0,FUN_00011b80);
  fleet_enter_system(iVar1,DAT_000b4850);
  fleet_hold(iVar1,0);
  return 0xffffffff;
}

/* ---- FUN_00011b80 @ 0x00011b80  size=57 ---- */
undefined4 FUN_00011b80(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    uVar1 = object_is_absent(';');
    if ((char)uVar1 != '\0') {
      race_dialog_start('\x04',0x15a,param_3);
      return 0xffffffff;
    }
  }
  queue_schedule_event(0x11ad0,3);
  return 0;
}

/* ---- FUN_00011bc0 @ 0x00011bc0  size=375 ---- */
void FUN_00011bc0(int param_1,ushort param_2)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  ushort *puVar4;
  int iVar5;
  short sVar6;
  
  if ((((param_1 == 0) && (uVar2 = queue_is_scheduled(0x11d40), (char)uVar2 != '\0')) &&
      (uVar3 = object_is_absent('T'), (char)uVar3 != '\0')) &&
     (bVar1 = object_test_flag('T',0x40), bVar1)) {
    sVar6 = 0;
    do {
      puVar4 = (ushort *)colony_find(sVar6);
      if (((puVar4 != (ushort *)0x0) &&
          (iVar5 = planet_get_system(*puVar4), (ushort)iVar5 == param_2)) &&
         (*(char *)((int)puVar4 + 9) == '\x01')) {
        race_dialog_start('\n',0x4b0,0);
        break;
      }
      sVar6 = sVar6 + 1;
    } while (sVar6 < 0x404);
  }
  if (((param_1 == 0) && (param_2 == 0x83)) && (DAT_000b488f != '\0')) {
    DAT_000b488f = '\0';
    queue_schedule_event(0x12b10,0);
  }
  if ((param_1 == 0) && (uVar2 = system_test_flag(param_2,0x80), (char)uVar2 != '\0')) {
    if (param_2 < 0x5e) {
      if (param_2 == 0x2d) {
        DAT_000b4894 = 1;
      }
    }
    else if (param_2 < 0x5f) {
      DAT_000b4893 = 1;
    }
    else if (param_2 == 0x75) {
      DAT_000b4895 = 1;
    }
  }
  uVar2 = race_test_flag('\x06',0x40);
  if ((((char)uVar2 == '\0') && (param_1 == 0)) && (param_2 == 0xc)) {
    for (; iVar5 = fleet_count(), param_1 < iVar5; param_1 = param_1 + 1) {
      iVar5 = fleet_get_ship_race(param_1);
      if ((char)iVar5 == '\x06') {
        fleet_hold(param_1,0);
      }
    }
  }
  if (((param_1 == 0) && (param_2 == 0x5c)) &&
     (uVar2 = system_test_flag(0x5c,0x200), (char)uVar2 == '\0')) {
    system_set_flag(0x5c,0x200,'\x01');
    queue_schedule_event(0x11ea0,5);
    queue_schedule_event(0x11f00,8);
  }
  return;
}

/* ---- FUN_00011d40 @ 0x00011d40  size=268 ---- */
undefined4 FUN_00011d40(void)

{
  char *pcVar1;
  int iVar2;
  undefined2 *puVar3;
  short *psVar4;
  undefined4 uVar5;
  short sVar6;
  int iVar7;
  
  if (DAT_000b4850 != 0x42) {
    colony_set_rate_all_race('\x01',0,0);
    for (iVar7 = 0; iVar2 = fleet_count(), iVar7 < iVar2; iVar7 = iVar7 + 1) {
      iVar2 = fleet_get(iVar7);
      if ((iVar2 != 0) && (*(char *)(iVar2 + 0x22) == '\0')) {
        for (pcVar1 = *(char **)(iVar2 + 0x2c); pcVar1 != (char *)0x0;
            pcVar1 = *(char **)(pcVar1 + 4)) {
          if (*pcVar1 == '\x01') {
            pcVar1[1] = '\0';
          }
        }
      }
    }
    puVar3 = object_get('\x01');
    sVar6 = 0;
    *(undefined4 *)(puVar3 + 5) = 0;
    do {
      psVar4 = colony_find(sVar6);
      if ((psVar4 != (short *)0x0) && (*(char *)((int)psVar4 + 9) == '\x01')) {
        psVar4[8] = 0;
      }
      sVar6 = sVar6 + 1;
    } while (sVar6 < 0x404);
    if (DAT_000b4852 != 0x1fd) {
      race_dialog_start('\x01',0xb3,0);
    }
    iVar7 = digsite_find_by_planet(0x53);
    digsite_set_flag((ushort)iVar7,1,'\0');
    uVar5 = object_is_absent('T');
    if ((char)uVar5 != '\0') {
      race_dialog_start('\v',0xd17,0);
      object_mark_used('T');
    }
    DAT_000b489a = 1;
    queue_schedule_event(0x12680,0);
    return 0xffffffff;
  }
  return 0;
}

/* ---- FUN_00011e50 @ 0x00011e50  size=23 ---- */
undefined4 FUN_00011e50(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x4d8,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011e70 @ 0x00011e70  size=12 ---- */
int FUN_00011e70(undefined4 param_1,int param_2)

{
  return (param_2 == 0) - 1;
}

/* ---- FUN_00011e80 @ 0x00011e80  size=28 ---- */
undefined4 FUN_00011e80(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    uVar1 = dialog_slot27_topic();
    race_dialog_start('\x1c',(ushort)uVar1,param_3);
  }
  return 0xffffffff;
}

/* ---- FUN_00011ea0 @ 0x00011ea0  size=23 ---- */
undefined4 FUN_00011ea0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd23,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011ec0 @ 0x00011ec0  size=23 ---- */
undefined4 FUN_00011ec0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd24,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011ee0 @ 0x00011ee0  size=23 ---- */
undefined4 FUN_00011ee0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd25,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011f00 @ 0x00011f00  size=23 ---- */
undefined4 FUN_00011f00(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd26,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011f20 @ 0x00011f20  size=38 ---- */
undefined4 FUN_00011f20(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x4dc,param_3);
  queue_schedule_event(0x11f50,2);
  return 0xffffffff;
}

/* ---- FUN_00011f50 @ 0x00011f50  size=33 ---- */
undefined4 FUN_00011f50(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd20,param_3);
  object_consume('Q');
  return 0xffffffff;
}
