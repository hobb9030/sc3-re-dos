/* ==================================================================
 * src_reconstructed/game/misc/batch_055c10_0589f0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00055c10@00055c10, FUN_00055ce0@00055ce0, FUN_00055d40@00055d40, FUN_00055d60@00055d60, FUN_00058000@00058000, FUN_00058170@00058170, FUN_00058250@00058250, FUN_00058290@00058290, FUN_000582d0@000582d0, FUN_000582e0@000582e0, FUN_000582f0@000582f0, FUN_00058340@00058340, FUN_00058350@00058350, FUN_00058360@00058360, FUN_00058370@00058370, FUN_00058460@00058460, FUN_00058570@00058570, FUN_00058580@00058580, FUN_00058590@00058590, FUN_000585c0@000585c0, FUN_000585d0@000585d0, FUN_000585e0@000585e0, FUN_000587a0@000587a0, FUN_000589e0@000589e0, FUN_000589f0@000589f0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00055c10 @ 0x00055c10  size=194 ---- */
undefined4 *
FUN_00055c10(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
            undefined4 param_6)

{
  ushort uVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  if ((*(ushort *)(param_2 + 0x1c) & 4) != 0) {
    puVar3 = melee_object_new("Xchagger Confusion");
    if (puVar3 != (undefined4 *)0x0) {
      *(undefined1 *)((int)puVar3 + 0x1f) = 0;
      *(undefined2 *)(puVar3 + 8) = 200;
      uVar1 = *(ushort *)(param_1 + 0x1c);
      puVar3[3] = FUN_00055b60;
      *(int *)((int)puVar3 + 0x43) = param_2;
      *(ushort *)(puVar3 + 7) = uVar1 & 3 | 0x440;
      *(undefined4 *)((int)puVar3 + 0x3f) = *(undefined4 *)(param_1 + 0x3f);
      entity_set_class((int)puVar3,0);
      iVar4 = melee_object_first();
      melee_object_insert_before((int)puVar3,iVar4);
    }
    *(undefined2 *)(param_1 + 0x20) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
    play_sfx(*(ushort *)(iVar2 + 0x56),1);
    melee_queue_ship_push((uint)*(ushort *)(param_2 + 0x1c),0x8a);
    return (undefined4 *)0x0;
  }
  puVar3 = projectile_impact(param_1,param_2,param_5,param_1,param_5,param_6);
  return puVar3;
}

/* ---- FUN_00055ce0 @ 0x00055ce0  size=91 ---- */
void FUN_00055ce0(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  *(undefined1 *)(iVar1 + 0x27) = 0;
  if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-3);
    if (cVar2 != '\0') {
      play_sfx(*(ushort *)(iVar1 + 0x54),1);
      iVar3 = FUN_00055890(param_1);
      if (iVar3 != 0) {
        melee_object_append(iVar3);
      }
      *(undefined1 *)(iVar1 + 0x1a) = 4;
    }
  }
  return;
}

/* ---- FUN_00055d40 @ 0x00055d40  size=17 ---- */
void FUN_00055d40(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1d) = 0x1e;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1e) = 3;
  return;
}

/* ---- FUN_00055d60 @ 0x00055d60  size=3 ---- */
undefined1 FUN_00055d60(void)

{
  return 0x14;
}

/* ---- FUN_00058000 @ 0x00058000  size=303 ---- */
void FUN_00058000(void)

{
  char cVar1;
  bool bVar2;
  uint uVar3;
  
  uVar3 = race_test_flag('\x06',1);
  choice_set_selected(0x800e,0,(char)uVar3 == '\0');
  uVar3 = race_test_flag('\x06',1);
  if (((char)uVar3 != '\0') || (cVar1 = '\0', DAT_000b48c8 != '\0')) {
    cVar1 = '\x01';
  }
  choice_set_selected(0x800e,1,cVar1);
  uVar3 = race_test_flag('\x06',1);
  if (((char)uVar3 != '\0') || (cVar1 = '\0', DAT_000b48c8 != '\0')) {
    cVar1 = '\x01';
  }
  choice_set_selected(0x800e,2,cVar1);
  choice_set_selected(0x800e,3,DAT_000b48c8);
  bVar2 = object_test_flag('M',4);
  choice_set_selected(0x8014,2,!bVar2);
  choice_set_selected(0x8016,4,DAT_000b4896);
  choice_set_selected(0x801f,0,DAT_000b488e == '\0');
  choice_set_selected(0x801f,0,DAT_000b488e);
  uVar3 = system_test_flag(0x5a,4);
  choice_set_selected(0x8001,9,(char)uVar3);
  return;
}

/* ---- FUN_00058170 @ 0x00058170  size=217 ---- */
void FUN_00058170(ushort param_1,ushort param_2)

{
  bool bVar1;
  ushort uVar2;
  
  switch(param_2) {
  case 0:
    uVar2 = 2;
    break;
  case 1:
    uVar2 = 3;
    break;
  case 2:
    uVar2 = 7;
    break;
  case 3:
    uVar2 = 6;
    break;
  case 4:
    uVar2 = 5;
    break;
  default:
    goto LAB_000581d7;
  }
  choice_set_selected(param_1,uVar2,'\x01');
LAB_000581d7:
  bVar1 = choice_is_asked(param_1,7);
  if ((((bVar1) && (bVar1 = choice_is_asked(param_1,6), bVar1)) &&
      (bVar1 = choice_is_asked(param_1,5), bVar1)) && (bVar1 = choice_is_asked(param_1,8), !bVar1))
  {
    choice_set_selected(param_1,8,'\x01');
  }
  if (param_2 != 9) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_00058250 @ 0x00058250  size=51 ---- */
void FUN_00058250(ushort param_1,short param_2)

{
  if (param_2 == 2) {
    choice_set_selected(param_1,3,'\x01');
    choice_set_selected(param_1,2,'\0');
  }
  return;
}

/* ---- FUN_00058290 @ 0x00058290  size=64 ---- */
undefined4 FUN_00058290(void)

{
  undefined4 uVar1;
  
  system_set_flag(0x5a,1,'\0');
  system_mark_visited(0x5a);
  planet_mark_explored(0x2be);
  uVar1 = queue_schedule_event(0x11ee0,0);
  return uVar1;
}

/* ---- FUN_000582d0 @ 0x000582d0  size=1 ---- */
void FUN_000582d0(void)

{
  return;
}

/* ---- FUN_000582e0 @ 0x000582e0  size=8 ---- */
void FUN_000582e0(void)

{
  DAT_000b4896 = 1;
  return;
}

/* ---- FUN_000582f0 @ 0x000582f0  size=76 ---- */
void FUN_000582f0(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if (2 < param_2) {
    if (param_2 < 4) {
      uVar1 = 4;
    }
    else {
      if (param_2 != 4) {
        return;
      }
      choice_set_selected(param_1,4,'\0');
      uVar1 = 5;
    }
    choice_set_selected(param_1,uVar1,'\x01');
  }
  return;
}

/* ---- FUN_00058340 @ 0x00058340  size=8 ---- */
void FUN_00058340(void)

{
  DAT_000b488e = 1;
  return;
}

/* ---- FUN_00058350 @ 0x00058350  size=10 ---- */
void FUN_00058350(void)

{
  DAT_000b4856 = 5;
  return;
}

/* ---- FUN_00058360 @ 0x00058360  size=8 ---- */
void FUN_00058360(void)

{
  DAT_000b488d = 1;
  return;
}

/* ---- FUN_00058370 @ 0x00058370  size=8 ---- */
void FUN_00058370(void)

{
  DAT_000b4898 = 1;
  return;
}

/* ---- FUN_00058460 @ 0x00058460  size=219 ---- */
void FUN_00058460(void)

{
  char cVar1;
  undefined4 uVar2;
  
  choice_set_selected(0x8036,4,DAT_000b488d);
  choice_set_selected(0x8036,5,DAT_000b48ac);
  uVar2 = object_is_absent('^');
  if ((char)uVar2 != '\0') {
    cVar1 = race_get_class('\x01');
    if (cVar1 == '\0') {
      cVar1 = '\x01';
      goto LAB_000584b2;
    }
  }
  cVar1 = '\0';
LAB_000584b2:
  choice_set_selected(0x8036,6,cVar1);
  choice_set_selected(0x803d,2,DAT_000b48ab);
  choice_set_selected(0x803d,3,DAT_000b48ac);
  choice_set_selected(0x803d,4,DAT_000b48ab);
  choice_set_selected(0x803d,5,DAT_000b48ab);
  choice_set_selected(0x803d,6,DAT_000b48ab);
  return;
}

/* ---- FUN_00058570 @ 0x00058570  size=15 ---- */
void FUN_00058570(void)

{
  race_set_class('\x01','\x01');
  return;
}

/* ---- FUN_00058580 @ 0x00058580  size=15 ---- */
void FUN_00058580(void)

{
  race_set_class('\x01','\0');
  return;
}

/* ---- FUN_00058590 @ 0x00058590  size=47 ---- */
void FUN_00058590(void)

{
  queue_schedule_event(0x128c0,1);
  system_set_flag(0x83,1,'\0');
  system_mark_visited(0x83);
  return;
}

/* ---- FUN_000585c0 @ 0x000585c0  size=10 ---- */
void FUN_000585c0(void)

{
  race_set_met('\x01');
  return;
}

/* ---- FUN_000585d0 @ 0x000585d0  size=8 ---- */
void FUN_000585d0(void)

{
  DAT_000b4891 = 1;
  return;
}

/* ---- FUN_000585e0 @ 0x000585e0  size=10 ---- */
void FUN_000585e0(void)

{
  planet_mark_explored(0x1fd);
  return;
}

/* ---- FUN_000587a0 @ 0x000587a0  size=515 ---- */
void FUN_000587a0(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  
  choice_set_selected(0x804d,1,DAT_000b488a);
  choice_set_selected(0x8053,2,DAT_000b489c);
  choice_set_selected(0x8054,2,DAT_000b4880);
  choice_set_selected(0x8055,3,DAT_000b489c);
  bVar1 = choice_is_asked(0x8056,0);
  if (((bVar1) || (DAT_000b48a9 != '\0')) || (DAT_000b489c == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x8056,0,cVar2);
  choice_set_selected(0x8056,3,DAT_000b4880);
  choice_set_selected(0x8076,2,DAT_000b48a1);
  choice_set_selected(0x8076,3,DAT_000b4880);
  choice_set_selected(0x8077,1,DAT_000b48a1);
  choice_set_selected(0x808b,0,DAT_000b489d);
  bVar1 = choice_is_asked(0x808b,1);
  if ((bVar1) || (DAT_000b489d != '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x808b,1,cVar2);
  choice_set_selected(0x808b,3,DAT_000b4880);
  choice_set_selected(0x808c,1,DAT_000b489d);
  choice_set_selected(0x808c,3,DAT_000b4880);
  uVar3 = object_is_absent('A');
  choice_set_selected(0x809d,0,(char)uVar3);
  uVar3 = object_is_absent('A');
  choice_set_selected(0x80a5,2,(char)uVar3);
  uVar3 = object_is_absent('^');
  if ((char)uVar3 != '\0') {
    uVar3 = race_is_met('\x02');
    if ((char)uVar3 == '\0') {
      cVar2 = '\x01';
      goto LAB_00058979;
    }
  }
  cVar2 = '\0';
LAB_00058979:
  choice_set_selected(0x80b8,0,cVar2);
  choice_set_selected(0x8069,1,DAT_000b489d);
  return;
}

/* ---- FUN_000589e0 @ 0x000589e0  size=8 ---- */
void FUN_000589e0(void)

{
  DAT_000b48a0 = 1;
  return;
}

/* ---- FUN_000589f0 @ 0x000589f0  size=8 ---- */
void FUN_000589f0(void)

{
  DAT_000b48a9 = 1;
  return;
}
