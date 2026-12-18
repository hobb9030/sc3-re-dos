/* ==================================================================
 * src_reconstructed/game/misc/batch_010010_010c50.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00010010@00010010, FUN_00010320@00010320, FUN_000103e0@000103e0, FUN_00010400@00010400, FUN_00010450@00010450, FUN_00010470@00010470, FUN_000104e0@000104e0, FUN_00010510@00010510, FUN_000105a0@000105a0, FUN_00010660@00010660, FUN_00010720@00010720, FUN_00010780@00010780, FUN_00010820@00010820, FUN_000109f0@000109f0, FUN_00010a10@00010a10, FUN_00010a30@00010a30, FUN_00010a40@00010a40, FUN_00010a80@00010a80, FUN_00010ac0@00010ac0, FUN_00010b00@00010b00, FUN_00010b40@00010b40, FUN_00010b80@00010b80, FUN_00010bc0@00010bc0, FUN_00010bf0@00010bf0, FUN_00010c50@00010c50
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00010010 @ 0x00010010  size=1 ---- */
void FUN_00010010(void)

{
  return;
}

/* ---- FUN_00010320 @ 0x00010320  size=184 ---- */
void FUN_00010320(void)

{
  FUN_00013cb0();
  set_viewport(0,0x50);
  show_message_by_id(0x389);
  show_message_by_id(0x385);
  show_message_by_id(0x387);
  show_message_by_id(0x38a);
  show_message_by_id(0x386);
  show_message_by_id(0x388);
  FUN_00013cf0();
  queue_schedule_event(0x10510,0);
  queue_schedule_event(0x10c50,0);
  queue_schedule_event(0x103e0,1);
  queue_schedule_event(0x10400,2);
  queue_schedule_event(0x10470,0x14);
  queue_schedule_event(0x105a0,0x1e);
  queue_schedule_event(0x10d00,100);
  return;
}

/* ---- FUN_000103e0 @ 0x000103e0  size=23 ---- */
undefined4 FUN_000103e0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd00,param_3);
  return 0xffffffff;
}

/* ---- FUN_00010400 @ 0x00010400  size=65 ---- */
undefined4 FUN_00010400(void)

{
  int iVar1;
  
  iVar1 = fleet_create(0x86,2);
  fleet_add_ship(iVar1,4,-1);
  fleet_enter_system(iVar1,0x3d);
  fleet_hold(iVar1,0);
  return 0xffffffff;
}

/* ---- FUN_00010450 @ 0x00010450  size=30 ---- */
undefined4 FUN_00010450(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  
  cVar1 = FUN_000104e0();
  if (cVar1 == '\0') {
    return 0;
  }
  race_dialog_start('\0',0,param_3);
  return 0xffffffff;
}

/* ---- FUN_00010470 @ 0x00010470  size=101 ---- */
undefined4 FUN_00010470(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  while( true ) {
    iVar1 = fleet_count();
    if (iVar1 <= iVar2) {
      iVar2 = fleet_create(0x1f1,2);
      fleet_add_ship(iVar2,4,-1);
      fleet_set_flag(iVar2,0x200,'\x01');
      return 0x14;
    }
    iVar1 = fleet_get_ship_race(iVar2);
    if (((char)iVar1 == '\x04') && (iVar1 = fleet_get(iVar2), *(short *)(iVar1 + 2) == 0x1f1))
    break;
    iVar2 = iVar2 + 1;
  }
  return 0x14;
}

/* ---- FUN_000104e0 @ 0x000104e0  size=42 ---- */
undefined1 FUN_000104e0(void)

{
  uint uVar1;
  undefined1 uVar2;
  uint uVar3;
  
  uVar2 = 1;
  uVar3 = 0;
  do {
    uVar1 = race_test_flag((&DAT_000ae578)[uVar3],1);
    if ((char)uVar1 == '\0') {
      uVar2 = 0;
    }
    uVar3 = uVar3 + 1;
  } while (uVar3 < 9);
  return uVar2;
}

/* ---- FUN_00010510 @ 0x00010510  size=141 ---- */
undefined4 FUN_00010510(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  undefined4 uVar2;
  
  cVar1 = FUN_000104e0();
  if (cVar1 == '\0') {
    DAT_000b487c = DAT_000b487c + 1;
    if (0xe < DAT_000b487c) {
      DAT_000b487c = 0;
      race_dialog_start('\v',0xd29,param_3);
      return 0;
    }
  }
  else {
    if (DAT_000b4897 == '\0') {
      DAT_000b4897 = '\x01';
      queue_schedule_event(0x10450,5);
    }
    uVar2 = object_is_absent(';');
    if ((char)uVar2 != '\0') {
      queue_cancel_event(0x10d00);
      queue_schedule_event(0x10d00,1);
      return 0xffffffff;
    }
  }
  return 0;
}

/* ---- FUN_000105a0 @ 0x000105a0  size=187 ---- */
undefined4 FUN_000105a0(void)

{
  int iVar1;
  ushort *puVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  
  iVar1 = fleet_create(0x166,1);
  fleet_add_ship(iVar1,0x1a,-1);
  fleet_add_ship(iVar1,0x1a,-1);
  fleet_add_ship(iVar1,0x1a,-1);
  uVar5 = 0x22d;
  fleet_set_handlers(iVar1,FUN_00010660,FUN_00010720);
  iVar4 = 0;
  iVar3 = 0;
  do {
    puVar2 = (ushort *)colony_find((short)iVar3);
    if ((*(char *)((int)puVar2 + 9) == '\x0f') && (iVar4 < *(int *)(puVar2 + 0xd))) {
      uVar5 = *puVar2;
      iVar4 = *(int *)(puVar2 + 0xd);
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x404);
  iVar4 = planet_get_system(uVar5);
  fleet_enter_system(iVar1,(ushort)iVar4);
  fleet_set_destination(iVar1,uVar5);
  return 10;
}

/* ---- FUN_00010660 @ 0x00010660  size=178 ---- */
undefined4 FUN_00010660(int param_1,ushort param_2)

{
  int iVar1;
  undefined4 *puVar2;
  char *pcVar3;
  
  if ((short)param_2 == -1) {
    fleet_destroy(param_1);
  }
  else {
    iVar1 = colony_get_production(param_2);
    colony_sub_production(param_2,iVar1 / 2);
    colony_add_production(0x324,(iVar1 / 2) / 2);
    DAT_000b48e9 = 1;
    puVar2 = planet_format_name(param_2);
    if (DAT_000b4930 == 0) {
      pcVar3 = &DAT_000a0010;
    }
    else {
      pcVar3 = "another ";
    }
    sprintf(&DAT_000e5750,"Sir, we\'ve received %sdistress call from the Mycon on %s.",pcVar3,puVar2
           );
    race_dialog_start('\v',0xd14,(int)(short)param_2);
    DAT_000b4930 = DAT_000b4930 + 1;
    fleet_set_destination(param_1,0xffff);
  }
  return 0xffffffff;
}

/* ---- FUN_00010720 @ 0x00010720  size=96 ---- */
undefined4 FUN_00010720(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0) {
    race_dialog_start('\x1a',0xc00,0);
    DAT_000b4934 = DAT_000b4934 + 1;
    if (DAT_000b4934 == 3) {
      queue_cancel_event(0x105a0);
    }
  }
  else {
    iVar1 = fleet_get(param_2);
    if ((*(byte *)(iVar1 + 4) & 0x80) != 0) {
      FUN_00010660(param_1,*(ushort *)(iVar1 + 2));
    }
    battle_autoresolve(param_1,param_2);
  }
  return 0xffffffff;
}

/* ---- FUN_00010780 @ 0x00010780  size=155 ---- */
undefined4 FUN_00010780(int param_1,ushort param_2)

{
  bool bVar1;
  uint uVar2;
  code *pcVar3;
  int iVar4;
  
  if (param_1 != 0) {
    return 0;
  }
  if (param_2 < 0x5c) {
    return 0;
  }
  if (param_2 < 0x5d) {
    if (DAT_000b48c9 == '\0') {
      return 0;
    }
    if (DAT_000b48cc != '\0') {
      return 0;
    }
    uVar2 = queue_is_scheduled(0x12720);
    if ((char)uVar2 != '\0') {
      return 0;
    }
    uVar2 = queue_is_scheduled(0x12700);
    if ((char)uVar2 != '\0') {
      return 0;
    }
    queue_schedule_event(0x12700,1);
    iVar4 = 5;
    pcVar3 = FUN_00012720;
  }
  else {
    if (param_2 != 0x2be) {
      return 0;
    }
    uVar2 = queue_is_scheduled(0x11840);
    if ((char)uVar2 != '\0') {
      return 0;
    }
    bVar1 = choice_is_asked(0xd11,0);
    if (bVar1) {
      return 0;
    }
    iVar4 = 1;
    pcVar3 = FUN_00011840;
  }
  queue_schedule_event((int)pcVar3,iVar4);
  return 0;
}

/* ---- FUN_00010820 @ 0x00010820  size=451 ---- */
undefined4 FUN_00010820(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined3 uVar6;
  uint uVar2;
  undefined4 uVar3;
  code *pcVar4;
  char *pcVar5;
  ushort uVar7;
  
  if (DAT_000b4868 == 0) {
    pcVar4 = FUN_00010a40;
LAB_00010848:
    iVar1 = FUN_00019420(pcVar4,5);
  }
  else {
    iVar1 = DAT_000b4868;
    if (DAT_000b4868 == 1) {
      pcVar4 = FUN_00010a30;
      goto LAB_00010848;
    }
  }
  uVar3 = CONCAT22((short)((uint)iVar1 >> 0x10),DAT_000b4852);
  uVar6 = (undefined3)((uint)uVar3 >> 8);
  if (DAT_000b4852 < 0x19b) {
    if (DAT_000b4852 < 0xdb) {
      if (DAT_000b4852 < 0x53) goto LAB_000109de;
      if (0x53 < DAT_000b4852) {
        if (DAT_000b4852 != 0x5c) {
          return CONCAT31(uVar6,1);
        }
        if ((DAT_000b48c8 != '\0') && (uVar3 = object_is_absent('L'), (char)uVar3 != '\0')) {
          race_dialog_start('\v',0xdaa,param_3);
          pcVar5 = artifact_transport_to_surface('\x01');
          return (uint)pcVar5 & 0xffffff00;
        }
        uVar2 = race_dialog_start('\v',0xdab,param_3);
        return uVar2 & 0xffffff00;
      }
      goto LAB_000108d7;
    }
    if (DAT_000b4852 < 0xdc) goto LAB_000108d7;
    if (DAT_000b4852 < 0x156) goto LAB_000109de;
    if (0x156 < DAT_000b4852) {
      if (DAT_000b4852 != 0x177) {
        return CONCAT31(uVar6,1);
      }
      goto LAB_000108d7;
    }
    uVar3 = 1;
    pcVar4 = FUN_00012610;
  }
  else {
    if (0x19b < DAT_000b4852) {
      if (DAT_000b4852 < 0x285) {
        if (DAT_000b4852 < 0x202) goto LAB_000109de;
        if ((0x202 < DAT_000b4852) && (DAT_000b4852 != 0x235)) {
          return CONCAT31(uVar6,1);
        }
      }
      else if (0x285 < DAT_000b4852) {
        if (DAT_000b4852 < 0x2d3) goto LAB_000109de;
        if ((0x2d3 < DAT_000b4852) && (DAT_000b4852 != 0x314)) {
          return CONCAT31(uVar6,1);
        }
      }
    }
LAB_000108d7:
    uVar2 = planet_test_flag(DAT_000b4852,0x1000);
    if (((char)uVar2 == '\0') && (uVar3 = object_is_absent('E'), (char)uVar3 == '\0')) {
      uVar2 = race_dialog_start('\n',0x4d3,param_3);
      return uVar2 & 0xffffff00;
    }
    uVar3 = object_is_absent('E');
    if ((char)uVar3 == '\0') {
      if (DAT_000b4852 == 0x53) {
        uVar7 = 0x4f5;
      }
      else if (DAT_000b4852 == 0xdb) {
        uVar7 = 0x4fb;
      }
      else {
        uVar7 = 0x4d3;
      }
      uVar2 = race_dialog_start('\n',uVar7,param_3);
      return uVar2 & 0xffffff00;
    }
    if (DAT_000b4852 != 0x53) {
      if (DAT_000b4852 == 0xdb) {
        uVar3 = FUN_00019420(FUN_00010a10,3);
        return CONCAT31((int3)((uint)uVar3 >> 8),1);
      }
      goto LAB_000109de;
    }
    uVar3 = 3;
    pcVar4 = FUN_000109f0;
  }
  uVar3 = FUN_00019420(pcVar4,uVar3);
LAB_000109de:
  return CONCAT31((int3)((uint)uVar3 >> 8),1);
}

/* ---- FUN_000109f0 @ 0x000109f0  size=23 ---- */
undefined4 FUN_000109f0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x4f6,param_3);
  return 0xffffffff;
}

/* ---- FUN_00010a10 @ 0x00010a10  size=23 ---- */
undefined4 FUN_00010a10(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x4fc,param_3);
  return 0xffffffff;
}

/* ---- FUN_00010a30 @ 0x00010a30  size=6 ---- */
undefined4 FUN_00010a30(void)

{
  return 0xffffffff;
}

/* ---- FUN_00010a40 @ 0x00010a40  size=51 ---- */
undefined4 FUN_00010a40(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\n',0x47f,param_3);
  queue_schedule_event(0x10a80,10);
  return 0xffffffff;
}

/* ---- FUN_00010a80 @ 0x00010a80  size=51 ---- */
undefined4 FUN_00010a80(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\n',0x481,param_3);
  queue_schedule_event(0x10ac0,0x14);
  return 0xffffffff;
}

/* ---- FUN_00010ac0 @ 0x00010ac0  size=51 ---- */
undefined4 FUN_00010ac0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\n',0x484,param_3);
  queue_schedule_event(0x10b00,10);
  return 0xffffffff;
}

/* ---- FUN_00010b00 @ 0x00010b00  size=51 ---- */
undefined4 FUN_00010b00(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\n',0x487,param_3);
  queue_schedule_event(0x10b40,10);
  return 0xffffffff;
}

/* ---- FUN_00010b40 @ 0x00010b40  size=51 ---- */
undefined4 FUN_00010b40(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\n',0x48b,param_3);
  queue_schedule_event(0x10b80,10);
  return 0xffffffff;
}

/* ---- FUN_00010b80 @ 0x00010b80  size=51 ---- */
undefined4 FUN_00010b80(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = fleet_hostile_present();
  if ((char)uVar1 != '\0') {
    return 0;
  }
  race_dialog_start('\n',0x48f,param_3);
  queue_schedule_event(0x12320,100);
  return 0xffffffff;
}

/* ---- FUN_00010bc0 @ 0x00010bc0  size=33 ---- */
undefined4 FUN_00010bc0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x54c,param_3);
  object_consume('[');
  return 0xffffffff;
}

/* ---- FUN_00010bf0 @ 0x00010bf0  size=85 ---- */
short FUN_00010bf0(void)

{
  byte bVar1;
  
  bVar1 = (byte)(DAT_000b4852 >> 8);
  if (DAT_000b4852 < 0x202) {
    if (DAT_000b4852 < 0xdb) {
      if (DAT_000b4852 != 0x53) {
LAB_00010c42:
        return CONCAT11(bVar1,1);
      }
    }
    else if (0xdb < DAT_000b4852) {
      if (DAT_000b4852 < 0x177) goto LAB_00010c42;
      if ((0x177 < DAT_000b4852) && (DAT_000b4852 != 0x19b)) {
        return CONCAT11(bVar1,1);
      }
    }
  }
  else if (0x202 < DAT_000b4852) {
    if (DAT_000b4852 < 0x285) {
      if (DAT_000b4852 != 0x235) {
        return CONCAT11(bVar1,1);
      }
    }
    else if (0x285 < DAT_000b4852) {
      if (DAT_000b4852 < 0x2d3) goto LAB_00010c42;
      if ((0x2d3 < DAT_000b4852) && (DAT_000b4852 != 0x314)) {
        return CONCAT11(bVar1,1);
      }
    }
  }
  return (ushort)bVar1 << 8;
}

/* ---- FUN_00010c50 @ 0x00010c50  size=75 ---- */
undefined4 FUN_00010c50(void)

{
  char cVar1;
  ushort *puVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 1;
  do {
    iVar3 = fleet_count();
    if (iVar3 <= iVar4) {
      queue_schedule_event(0x10ca0,5);
      return 0xffffffff;
    }
    iVar3 = fleet_get_ship_race(iVar4);
    if ((char)iVar3 == '\x04') {
      puVar2 = (ushort *)fleet_get(iVar4);
      cVar1 = planet_richest_owner(*puVar2);
      if (cVar1 == '\0') {
        return 0;
      }
    }
    iVar4 = iVar4 + 1;
  } while( true );
}
