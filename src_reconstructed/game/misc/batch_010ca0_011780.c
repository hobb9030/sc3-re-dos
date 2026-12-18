/* ==================================================================
 * src_reconstructed/game/misc/batch_010ca0_011780.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00010ca0@00010ca0, FUN_00010d00@00010d00, FUN_00010df0@00010df0, FUN_00010e20@00010e20, FUN_00010e50@00010e50, FUN_00010ec0@00010ec0, FUN_00010f00@00010f00, FUN_00010fa0@00010fa0, FUN_00010ff0@00010ff0, FUN_00011010@00011010, FUN_00011030@00011030, FUN_000110f0@000110f0, FUN_00011140@00011140, FUN_00011220@00011220, FUN_00011240@00011240, FUN_00011270@00011270, FUN_00011410@00011410, FUN_00011480@00011480, FUN_000115c0@000115c0, FUN_00011650@00011650, FUN_000116b0@000116b0, FUN_000116c0@000116c0, FUN_000116d0@000116d0, FUN_00011740@00011740, FUN_00011780@00011780
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00010ca0 @ 0x00010ca0  size=90 ---- */
undefined4 FUN_00010ca0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 unaff_EBX;
  int iVar2;
  
  race_dialog_start('\n',0x4a2,unaff_EBX);
  iVar2 = 0;
  do {
    iVar1 = fleet_create(*(ushort *)((int)&DAT_000ae582 + iVar2),2);
    fleet_add_ship(iVar1,4,-1);
    iVar2 = iVar2 + 2;
    fleet_set_flag(iVar1,0x200,'\x01');
  } while (iVar2 != 8);
  return 0xffffffff;
}

/* ---- FUN_00010d00 @ 0x00010d00  size=239 ---- */
undefined4 FUN_00010d00(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  queue_cancel_event(0x10510);
  if (DAT_000b4897 == '\0') {
    DAT_000b4897 = '\x01';
    queue_schedule_event(0x10450,5);
  }
  if (DAT_000b4850 == 0x5e) {
    DAT_000b486c = DAT_000b486c + 1;
    if (DAT_000b486c < 3) {
      race_dialog_start('\n',0x4a4,param_3);
      return 0;
    }
    race_dialog_start('\x17',0xa82,param_3);
  }
  else {
    system_reset_contents(0x5e);
    uVar1 = system_mark_visited(0x5e);
    interface_push(uVar1);
    FUN_00013cb0();
    set_viewport(0,0x50);
    show_message_by_id(0x38d);
    FUN_00013cf0();
    race_dialog_start('\n',0x492,param_3);
    interface_pop();
    queue_schedule_event(0x11030,1);
    queue_schedule_event(0x10df0,1);
    queue_schedule_event(0x10e20,10);
  }
  return 0xffffffff;
}

/* ---- FUN_00010df0 @ 0x00010df0  size=37 ---- */
undefined4 FUN_00010df0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  if (DAT_000b4850 == 0x5e) {
    race_dialog_start('\n',0x493,param_3);
    return 0xffffffff;
  }
  return 0;
}

/* ---- FUN_00010e20 @ 0x00010e20  size=42 ---- */
undefined4 FUN_00010e20(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = race_test_flag('\x11',0x40);
  if ((char)uVar1 == '\0') {
    race_dialog_start('\v',0xd0e,param_3);
  }
  return 0xffffffff;
}

/* ---- FUN_00010e50 @ 0x00010e50  size=110 ---- */
void FUN_00010e50(void)

{
  short *psVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = fleet_count();
    if (iVar2 <= iVar3) {
LAB_00010ea9:
      system_set_flag(0x55,1,'\0');
      return;
    }
    psVar1 = (short *)fleet_get(iVar3);
    if ((psVar1 != (short *)0x0) && (*psVar1 == 0x80)) {
      iVar2 = fleet_get_ship_race(iVar3);
      if ((char)iVar2 == '\x11') {
        fleet_set_planet(iVar3,0x3e0);
        fleet_set_handlers(iVar3,FUN_00010ec0,FUN_00010f00);
        fleet_set_destination(iVar3,0x2a6);
        goto LAB_00010ea9;
      }
    }
    iVar3 = iVar3 + 1;
  } while( true );
}

/* ---- FUN_00010ec0 @ 0x00010ec0  size=50 ---- */
undefined4 FUN_00010ec0(int param_1,ushort param_2)

{
  colony_create(param_2,'\x11',0x28);
  fleet_set_handlers(param_1,0,0);
  fleet_set_side(param_1,0);
  return 0xffffffff;
}

/* ---- FUN_00010f00 @ 0x00010f00  size=16 ---- */
undefined4 FUN_00010f00(int param_1)

{
  fleet_set_destination(param_1,0x2a6);
  return 0xffffffff;
}

/* ---- FUN_00010fa0 @ 0x00010fa0  size=23 ---- */
undefined4 FUN_00010fa0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd19,param_3);
  return 0xffffffff;
}

/* ---- FUN_00010ff0 @ 0x00010ff0  size=23 ---- */
undefined4 FUN_00010ff0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd1f,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011010 @ 0x00011010  size=23 ---- */
undefined4 FUN_00011010(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x521,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011030 @ 0x00011030  size=179 ---- */
undefined4 FUN_00011030(void)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  uint uVar4;
  
  uVar4 = 0;
  bVar3 = true;
  do {
    uVar1 = race_test_flag((&DAT_000ae58a)[uVar4],1);
    if ((char)uVar1 == '\0') {
      bVar3 = false;
    }
    uVar4 = uVar4 + 1;
  } while (uVar4 < 5);
  if (bVar3) {
    iVar2 = fleet_create(0x123,2);
    fleet_add_ship(iVar2,2,-1);
    fleet_add_ship(iVar2,2,-1);
    fleet_add_ship(iVar2,2,-1);
    fleet_set_handlers(iVar2,0,FUN_000110f0);
    fleet_enter_system(iVar2,DAT_000b4850);
    fleet_hold(iVar2,0);
    queue_schedule_event(0x11140,5);
    return 0xffffffff;
  }
  return 0;
}

/* ---- FUN_000110f0 @ 0x000110f0  size=74 ---- */
undefined4 FUN_000110f0(int param_1,int param_2)

{
  ushort *puVar1;
  
  if (param_2 == 0) {
    race_dialog_start('\x02',0xce,param_1);
    fleet_destroy(param_1);
  }
  else {
    puVar1 = (ushort *)fleet_get(param_1);
    if (DAT_000b4850 != *puVar1) {
      fleet_enter_system(param_1,DAT_000b4850);
    }
    fleet_hold(param_1,0);
  }
  return 0xffffffff;
}

/* ---- FUN_00011140 @ 0x00011140  size=212 ---- */
undefined4 FUN_00011140(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (DAT_000b4850 == 0x2d) {
    DAT_000b4870 = DAT_000b4870 + 1;
    if (DAT_000b4870 < 3) {
      race_dialog_start('\n',0x4a4,param_3);
      return 0;
    }
    race_dialog_start('\x17',0xa82,param_3);
  }
  else {
    system_reset_contents(0x2d);
    uVar1 = system_mark_visited(0x2d);
    interface_push(uVar1);
    FUN_00013cb0();
    set_viewport(0,0x50);
    show_message_by_id(0x38e);
    FUN_00013cf0();
    race_dialog_start('\n',0x4a5,param_3);
    interface_pop();
    queue_schedule_event(0x11240,1);
    queue_schedule_event(0x11270,1);
    queue_schedule_event(0x11220,0xc);
    queue_schedule_event(0x11480,7);
  }
  return 0xffffffff;
}

/* ---- FUN_00011220 @ 0x00011220  size=23 ---- */
undefined4 FUN_00011220(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x4d2,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011240 @ 0x00011240  size=37 ---- */
undefined4 FUN_00011240(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  if (DAT_000b4850 != 0x2d) {
    return 0;
  }
  race_dialog_start('\n',0x4a6,param_3);
  return 0xffffffff;
}

/* ---- FUN_00011270 @ 0x00011270  size=415 ---- */
undefined4 FUN_00011270(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (DAT_000b4850 != 0x2d) {
    return 0;
  }
  iVar1 = fleet_create(0x147,2);
  fleet_add_ship(iVar1,0xd,-1);
  fleet_add_ship(iVar1,0xd,-1);
  fleet_add_ship(iVar1,0xd,-1);
  fleet_add_ship(iVar1,0xd,-1);
  fleet_add_ship(iVar1,0xd,-1);
  fleet_add_ship(iVar1,2,-1);
  fleet_add_ship(iVar1,2,-1);
  fleet_add_ship(iVar1,4,-1);
  fleet_add_ship(iVar1,4,-1);
  fleet_add_ship(iVar1,8,-1);
  fleet_add_ship(iVar1,8,-1);
  fleet_add_ship(iVar1,8,-1);
  fleet_add_ship(iVar1,8,-1);
  fleet_add_ship(iVar1,8,-1);
  fleet_add_ship(iVar1,5,-1);
  fleet_add_ship(iVar1,5,-1);
  fleet_add_ship(iVar1,0x14,-1);
  fleet_add_ship(iVar1,0x14,-1);
  fleet_set_handlers(iVar1,0,FUN_00011410);
  fleet_enter_system(iVar1,DAT_000b4850);
  fleet_hold(iVar1,0);
  uVar2 = queue_is_scheduled(0x11480);
  if ((char)uVar2 != '\0') {
    uVar3 = queue_cancel_event(0x11480);
    FUN_00011480(uVar3,0,FUN_00011410);
  }
  return 0xffffffff;
}

/* ---- FUN_00011410 @ 0x00011410  size=103 ---- */
undefined4 FUN_00011410(int param_1,int param_2)

{
  if (param_2 == 0) {
    interface_push(0);
    FUN_00013cb0();
    set_viewport(0,0x50);
    show_message_by_id(0x38b);
    FUN_00013cf0();
    race_dialog_start('\r',0x5e3,param_1);
    interface_pop();
  }
  else {
    fleet_destroy(param_2);
    fleet_enter_system(param_1,DAT_000b4850);
    fleet_hold(param_1,0);
  }
  return 0xffffffff;
}

/* ---- FUN_00011480 @ 0x00011480  size=315 ---- */
undefined4 FUN_00011480(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  DAT_000b4880 = 1;
  queue_schedule_event(0x115c0,1);
  queue_schedule_event(0x11650,1);
  queue_schedule_event(0x11740,3);
  queue_schedule_event(0x11890,10);
  queue_schedule_event(0x119c0,0x14);
  queue_schedule_event(0x11ad0,0x28);
  queue_schedule_event(0x11a30,0x46);
  queue_schedule_event(0x11aa0,0x5a);
  queue_schedule_event(0x12040,100);
  queue_schedule_event(0x12250,0x6e);
  queue_schedule_event(0x121f0,0x73);
  uVar1 = queue_is_scheduled(0x12320);
  if ((char)uVar1 != '\0') {
    queue_cancel_event(0x12320);
    queue_schedule_event(0x12320,0x82);
  }
  queue_schedule_event(0x121d0,0x8c);
  queue_schedule_event(0x12220,0xa0);
  queue_schedule_event(0x12380,0xaa);
  queue_schedule_event(0x12490,0xe6);
  if (DAT_000b4850 != 0x2d) {
    race_dialog_start('\v',0xd22,param_3);
  }
  queue_cancel_event(0x105a0);
  return 0xffffffff;
}

/* ---- FUN_000115c0 @ 0x000115c0  size=131 ---- */
undefined4 FUN_000115c0(void)

{
  int iVar1;
  short *psVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0;
  iVar1 = fleet_count();
  if (iVar1 < 1) {
    return 0;
  }
  do {
    psVar2 = (short *)fleet_get(iVar5);
    if ((((psVar2 != (short *)0x0) && ((char)psVar2[0x11] != '\0')) &&
        ((*(byte *)((int)psVar2 + 5) & 2) != 0)) && ((*(byte *)(psVar2 + 2) & 0x40) == 0)) {
      iVar1 = 0;
      while( true ) {
        iVar4 = fleet_count();
        if (iVar4 <= iVar1) break;
        psVar3 = (short *)fleet_get(iVar1);
        if ((psVar3 != (short *)0x0) && ((char)psVar3[0x11] == '\0')) {
          iVar4 = fleet_get_ship_race(iVar1);
          if (((char)iVar4 != '\x14') && (*psVar3 == *psVar2)) {
            fleet_hold(iVar5,iVar1);
            break;
          }
        }
        iVar1 = iVar1 + 1;
      }
    }
    iVar5 = iVar5 + 1;
    iVar1 = fleet_count();
    if (iVar1 <= iVar5) {
      return 0;
    }
  } while( true );
}

/* ---- FUN_00011650 @ 0x00011650  size=84 ---- */
undefined4 FUN_00011650(void)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  interface_push(uVar1);
  race_dialog_start('\v',0xd12,1);
  interface_pop();
  race_set_flag('\x16',2,'\x01');
  queue_schedule_event(0x116b0,0x14);
  return 0xffffffff;
}

/* ---- FUN_000116b0 @ 0x000116b0  size=16 ---- */
undefined4 FUN_000116b0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = queue_cancel_event(0x116d0);
  FUN_000116d0(uVar1,param_2,param_3);
  return 0xffffffff;
}

/* ---- FUN_000116c0 @ 0x000116c0  size=6 ---- */
undefined4 FUN_000116c0(void)

{
  return 0xffffffff;
}

/* ---- FUN_000116d0 @ 0x000116d0  size=111 ---- */
undefined4 FUN_000116d0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  interface_push(uVar1);
  race_dialog_start('\v',0xd13,param_3);
  object_mark_used('\x14');
  race_set_class('\x16','\x02');
  DAT_000b490d = 1;
  FUN_00013cb0();
  set_viewport(0,0x50);
  show_message_by_id(0x395);
  FUN_00013cf0();
  interface_pop();
  return 0xffffffff;
}

/* ---- FUN_00011740 @ 0x00011740  size=51 ---- */
undefined4 FUN_00011740(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\n',0x4bf,param_3);
  queue_schedule_event(0x11780,1);
  return 0xffffffff;
}

/* ---- FUN_00011780 @ 0x00011780  size=36 ---- */
undefined4 FUN_00011780(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\v',0xd0a,param_3);
  return 0xffffffff;
}
