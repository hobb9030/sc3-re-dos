/* ==================================================================
 * src_reconstructed/game/misc/batch_011f80_0126e0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00011f80@00011f80, FUN_00011fb0@00011fb0, FUN_00011ff0@00011ff0, FUN_00012040@00012040, FUN_00012170@00012170, FUN_000121a0@000121a0, FUN_000121d0@000121d0, FUN_00012220@00012220, FUN_00012250@00012250, FUN_000122a0@000122a0, FUN_000122d0@000122d0, FUN_00012320@00012320, FUN_00012360@00012360, FUN_00012380@00012380, FUN_000123c0@000123c0, FUN_00012430@00012430, FUN_00012450@00012450, FUN_00012490@00012490, FUN_000124e0@000124e0, FUN_00012500@00012500, FUN_00012520@00012520, FUN_00012610@00012610, FUN_00012630@00012630, FUN_00012680@00012680, FUN_000126e0@000126e0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00011f80 @ 0x00011f80  size=35 ---- */
undefined4 FUN_00011f80(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  colony_get_race(DAT_000b4852);
  race_dialog_start('\x1c',0xcfd,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011fb0 @ 0x00011fb0  size=55 ---- */
int FUN_00011fb0(void)

{
  undefined *puVar1;
  uint3 uVar2;
  int iVar3;
  ushort local_8 [2];
  
  iVar3 = 0;
  local_8[0] = 0x1a2;
  local_8[1] = 0x389;
  while( true ) {
    puVar1 = planet_get(*(ushort *)((int)local_8 + iVar3));
    uVar2 = (uint3)((uint)puVar1 >> 8);
    if ((puVar1 != (undefined *)0x0) && ((puVar1[3] & 8) != 0)) break;
    iVar3 = iVar3 + 2;
    if (3 < iVar3) {
      return CONCAT31(uVar2,1);
    }
  }
  return (uint)uVar2 << 8;
}

/* ---- FUN_00011ff0 @ 0x00011ff0  size=78 ---- */
undefined4 FUN_00011ff0(void)

{
  int iVar1;
  short *psVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar1 = fleet_count();
  if (iVar1 < 1) {
    return CONCAT31((int3)((uint)iVar1 >> 8),1);
  }
  do {
    psVar2 = (short *)fleet_get(iVar4);
    if (((psVar2 != (short *)0x0) && (DAT_000b4850 == *psVar2)) && ((char)psVar2[0x11] == '\x02')) {
      uVar3 = fleet_get_ship_race(iVar4);
      if ((char)uVar3 != '\x16') {
        return uVar3 & 0xffffff00;
      }
    }
    iVar4 = iVar4 + 1;
    iVar1 = fleet_count();
  } while (iVar4 < iVar1);
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

/* ---- FUN_00012040 @ 0x00012040  size=295 ---- */
undefined4 FUN_00012040(undefined4 param_1,undefined4 param_2)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_EBX;
  
  if (DAT_000b4850 == 0x75) {
    DAT_000b4874 = DAT_000b4874 + 1;
    if (DAT_000b4874 < 3) {
      race_dialog_start('\n',0x4a4,unaff_EBX);
      uVar3 = 0;
    }
    else {
      race_dialog_start('\x17',0xa82,unaff_EBX);
      uVar3 = 0xffffffff;
    }
  }
  else {
    system_reset_contents(0x75);
    uVar3 = system_mark_visited(0x75);
    interface_push(uVar3);
    FUN_00013cb0();
    set_viewport(0,0x50);
    show_message_by_id(0x38f);
    FUN_00013cf0();
    race_dialog_start('\v',0xd09,unaff_EBX);
    interface_pop();
    queue_schedule_event(0x12170,1);
    uVar1 = race_get_class('\x11');
    iVar2 = fleet_create(0x2a6,uVar1);
    fleet_add_ship(iVar2,0x11,-1);
    fleet_add_ship(iVar2,0x11,-1);
    fleet_enter_system(iVar2,0x75);
    fleet_set_side(iVar2,1);
    iVar2 = fleet_get(iVar2);
    *(int *)(iVar2 + 10) = *(int *)(iVar2 + 10) + -0xf0000;
    uVar3 = 0xffffffff;
    *(int *)(iVar2 + 0xe) = *(int *)(iVar2 + 0xe) + -0xf0000;
  }
  return uVar3;
}

/* ---- FUN_00012170 @ 0x00012170  size=37 ---- */
undefined4 FUN_00012170(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  if (DAT_000b4850 == 0x75) {
    race_dialog_start('\n',0x4c9,param_3);
    return 0xffffffff;
  }
  return 0;
}

/* ---- FUN_000121a0 @ 0x000121a0  size=33 ---- */
undefined4 FUN_000121a0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\0',0x70,param_3);
  return 0xffffffff;
}

/* ---- FUN_000121d0 @ 0x000121d0  size=23 ---- */
undefined4 FUN_000121d0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\x1a',0xbb9,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012220 @ 0x00012220  size=33 ---- */
undefined4 FUN_00012220(void)

{
  int iVar1;
  
  iVar1 = digsite_find_by_planet(0x2a6);
  digsite_set_flag((ushort)iVar1,1,'\0');
  return 0xffffffff;
}

/* ---- FUN_00012250 @ 0x00012250  size=72 ---- */
undefined4 FUN_00012250(void)

{
  queue_schedule_event(0x122a0,3);
  colony_set_rate_all_race('\x13',0,0x1e);
  colony_set_rate_all_race('\x13',3,0);
  DAT_000b48fc = DAT_000b48fc + 1;
  return 0xffffffff;
}

/* ---- FUN_000122a0 @ 0x000122a0  size=45 ---- */
undefined4 FUN_000122a0(void)

{
  race_dialog_start('\v',0xd0f,1);
  race_set_flag('\x17',2,'\x01');
  return 0xffffffff;
}

/* ---- FUN_000122d0 @ 0x000122d0  size=79 ---- */
undefined4 FUN_000122d0(undefined4 param_1,undefined4 param_2)

{
  undefined4 unaff_EBX;
  
  race_dialog_start('\n',0x4ff,unaff_EBX);
  object_consume('=');
  colony_set_rate_all_race('\x13',0,100);
  colony_set_rate_all_race('\x13',3,100);
  DAT_000b4900 = 1;
  return 0xffffffff;
}

/* ---- FUN_00012320 @ 0x00012320  size=52 ---- */
undefined4 FUN_00012320(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  if (DAT_000b4880 != '\0') {
    race_dialog_start('\n',0x490,param_3);
    return 0xffffffff;
  }
  return 0x82;
}

/* ---- FUN_00012360 @ 0x00012360  size=23 ---- */
undefined4 FUN_00012360(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xdac,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012380 @ 0x00012380  size=53 ---- */
undefined4 FUN_00012380(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x4d5,param_3);
  queue_schedule_event(0x123c0,1);
  queue_schedule_event(0x12450,10);
  return 0xffffffff;
}

/* ---- FUN_000123c0 @ 0x000123c0  size=108 ---- */
undefined4 FUN_000123c0(void)

{
  if (DAT_000b4852 != 0xd5) {
    return 0;
  }
  DAT_000b4904 = fleet_create(0x2d0,2);
  fleet_add_ship(DAT_000b4904,0x15,-1);
  fleet_enter_system(DAT_000b4904,0x1d);
  fleet_set_destination(DAT_000b4904,0xd5);
  fleet_set_handlers(DAT_000b4904,0,FUN_00012430);
  return 0xffffffff;
}

/* ---- FUN_00012430 @ 0x00012430  size=28 ---- */
undefined4 FUN_00012430(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    uVar1 = queue_cancel_event(0x12450);
    FUN_00012450(uVar1,0,param_3);
    return 0xffffffff;
  }
  return 0;
}

/* ---- FUN_00012450 @ 0x00012450  size=51 ---- */
undefined4 FUN_00012450(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\x14',0x8e9,param_3);
  fleet_destroy(DAT_000b4904);
  DAT_000b4904 = 0xffffffff;
  queue_cancel_event(0x123c0);
  return 0xffffffff;
}

/* ---- FUN_00012490 @ 0x00012490  size=67 ---- */
undefined4 FUN_00012490(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 == '\0') {
    uVar1 = race_test_flag('\x1b',0x40);
    if ((char)uVar1 != '\0') {
      race_dialog_start('\0',0x68,param_3);
      queue_schedule_event(0x124e0,0x14);
      return 0xffffffff;
    }
  }
  return 0;
}

/* ---- FUN_000124e0 @ 0x000124e0  size=23 ---- */
undefined4 FUN_000124e0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x513,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012500 @ 0x00012500  size=23 ---- */
undefined4 FUN_00012500(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x515,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012520 @ 0x00012520  size=231 ---- */
undefined4 FUN_00012520(int param_1,int param_2)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = fleet_get_ship_race(param_1);
  cVar1 = (char)iVar3;
  iVar3 = fleet_get_ship_race(param_2);
  cVar2 = (char)iVar3;
  if (((DAT_000b4880 == '\0') && (((cVar1 == '\x04' || (cVar2 == '\x04')) && (param_1 != 0)))) &&
     (param_2 != 0)) {
    battle_autoresolve(param_1,param_2);
LAB_000125fc:
    uVar4 = 0xffffffff;
  }
  else {
    if (DAT_000b492b == '\0') {
      uVar4 = object_is_absent('P');
      if ((char)uVar4 != '\0') {
        if (((cVar1 != '\x1a') && (cVar2 != '\x1a')) || ((cVar1 != '\x1b' && (cVar2 != '\x1b')))) {
          return 0;
        }
        race_set_class('\x1a','\0');
        uVar4 = race_set_class('\x1b','\0');
        interface_push(uVar4);
        FUN_00013cb0();
        set_viewport(0,0);
        show_message_by_id(0x397);
        FUN_00013cf0();
        race_dialog_start('\v',0xd1c,
                          CONCAT22((short)((uint)param_1 >> 0x10),CONCAT11(1,(char)param_1)));
        DAT_000b492b = '\x01';
        object_mark_used('P');
        interface_pop();
        goto LAB_000125fc;
      }
    }
    uVar4 = 0;
  }
  return uVar4;
}

/* ---- FUN_00012610 @ 0x00012610  size=23 ---- */
undefined4 FUN_00012610(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x50d,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012630 @ 0x00012630  size=77 ---- */
void FUN_00012630(void)

{
  int iVar1;
  short *psVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = fleet_count();
  if (iVar1 < 1) {
    return;
  }
  do {
    psVar2 = (short *)fleet_get(iVar3);
    if ((psVar2 != (short *)0x0) && (*psVar2 == 0x2e)) {
      iVar1 = fleet_get_ship_race(iVar3);
      if ((char)iVar1 == '\x02') {
        fleet_set_flag(iVar3,0x200,'\x01');
      }
    }
    iVar3 = iVar3 + 1;
    iVar1 = fleet_count();
  } while (iVar3 < iVar1);
  return;
}

/* ---- FUN_00012680 @ 0x00012680  size=83 ---- */
undefined4 FUN_00012680(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  bool bVar2;
  undefined4 uVar3;
  ushort uVar4;
  
  cVar1 = colony_get_race(DAT_000b4852);
  if (cVar1 != '\x01') {
    return 0;
  }
  bVar2 = object_test_flag('T',0x40);
  if (bVar2) {
    uVar3 = object_is_absent('T');
    if ((char)uVar3 != '\0') {
      uVar4 = 0x4b0;
      goto LAB_000126c2;
    }
  }
  uVar4 = 0x4b2;
LAB_000126c2:
  race_dialog_start('\n',uVar4,param_3);
  return 0xffffffff;
}

/* ---- FUN_000126e0 @ 0x000126e0  size=23 ---- */
undefined4 FUN_000126e0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x51b,param_3);
  return 0xffffffff;
}
