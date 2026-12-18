/* ==================================================================
 * src_reconstructed/game/misc/batch_052c60_053970.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00052c60@00052c60, FUN_00052c70@00052c70, FUN_00052cb0@00052cb0, FUN_00052d50@00052d50, FUN_00052dd0@00052dd0, FUN_00052f30@00052f30, FUN_00053010@00053010, FUN_00053020@00053020, FUN_000531f0@000531f0, FUN_00053200@00053200, FUN_00053240@00053240, FUN_000532f0@000532f0, FUN_00053530@00053530, FUN_00053590@00053590, FUN_000535e0@000535e0, FUN_000535f0@000535f0, FUN_00053620@00053620, FUN_00053630@00053630, FUN_00053650@00053650, FUN_000536b0@000536b0, FUN_00053780@00053780, FUN_00053850@00053850, FUN_00053900@00053900, FUN_00053960@00053960, FUN_00053970@00053970
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00052c60 @ 0x00052c60  size=16 ---- */
undefined4 FUN_00052c60(char param_1)

{
  if (param_1 != '\0') {
    return 0x10;
  }
  return 8;
}

/* ---- FUN_00052c70 @ 0x00052c70  size=47 ---- */
void FUN_00052c70(int param_1)

{
  undefined4 uVar1;
  
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x21) = 1;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x28) = 2;
  uVar1 = FUN_00052c60('\x01');
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2b) = (char)uVar1;
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2c) = (char)uVar1;
  return;
}

/* ---- FUN_00052cb0 @ 0x00052cb0  size=154 ---- */
undefined4 FUN_00052cb0(int param_1,int *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int local_30;
  undefined4 local_2c;
  ushort local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  undefined1 local_1e;
  undefined2 local_1d;
  code *local_1b;
  undefined2 local_17;
  undefined1 local_15;
  undefined1 local_14;
  
  local_30 = *(int *)(param_1 + 0x37);
  local_2c = *(undefined4 *)(param_1 + 0x3b);
  local_1e = *(undefined1 *)(param_1 + 0x1e);
  local_24 = 0x28;
  local_22 = 1;
  local_20 = 2;
  local_17 = 1;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3;
  local_26 = 0x50;
  local_1b = FUN_00052d50;
  local_1d = 0x3c;
  local_15 = 0x48;
  local_14 = 0;
  puVar2 = weapon_spawn_missile(&local_30);
  *param_2 = (int)puVar2;
  *puVar2 = "Ploxis Missile";
  *(undefined1 *)(*param_2 + 0x23) = 0;
  iVar1 = *param_2;
  *(undefined1 *)(iVar1 + 0x24) = 4;
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

/* ---- FUN_00052d50 @ 0x00052d50  size=120 ---- */
void FUN_00052d50(int param_1)

{
  short sVar1;
  int iVar2;
  byte local_10 [4];
  
  local_10[0] = *(byte *)(param_1 + 0x1e);
  if (*(char *)(param_1 + 0x23) == '\0') {
    iVar2 = FUN_000497f0(param_1,(char *)local_10,param_1);
    if (0 < iVar2) {
      *(byte *)(param_1 + 0x1e) = local_10[0];
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
    }
    *(undefined1 *)(param_1 + 0x23) = 0;
  }
  else {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
  }
  sVar1 = (0x3c - *(short *)(param_1 + 0x20)) * 4 + 0x28;
  if (0x27 < sVar1) {
    sVar1 = 0x28;
  }
  vec_set_polar((byte *)(param_1 + 0x26),(int)sVar1 << 0x11,local_10[0]);
  return;
}

/* ---- FUN_00052dd0 @ 0x00052dd0  size=340 ---- */
void FUN_00052dd0(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  uint uVar6;
  
  iVar3 = *(int *)((int)param_1 + 0x3f);
  piVar1 = param_2 + 4;
  sVar4 = -1;
  if ((*piVar1 != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
    iVar5 = *piVar1;
    sVar4 = 0;
    if ((*(ushort *)(iVar5 + 0x1c) >> 8 & 4) == 0) {
      *(undefined1 *)((int)param_2 + 0x17) = 0;
    }
    else if ((*(char *)(iVar5 + 0x22) != '\0') || ((*(ushort *)(iVar5 + 0x1c) >> 8 & 0x40) != 0)) {
      uVar2 = *(ushort *)((int)param_2 + 0x15);
      *(ushort *)((int)param_2 + 0x15) = uVar2 >> 1;
      if (uVar2 >> 1 == 0) {
        *(undefined2 *)((int)param_2 + 0x15) = 1;
      }
      if (*(char *)(*piVar1 + 0x22) == '\0') {
        *(undefined1 *)((int)param_2 + 0x17) = 0;
      }
      else {
        *piVar1 = 0;
      }
      sVar4 = 1;
    }
  }
  if ((*(char *)(iVar3 + 0x1a) != '\0') ||
     (*(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef, sVar4 == 0)) goto LAB_00052ee2;
  if ((*(ushort *)(param_1 + 8) < 3) &&
     (((0 < sVar4 || (*piVar1 != 0)) && (*(ushort *)((int)param_2 + 0x15) < 3)))) {
    if ((sVar4 < 1) && ((*(ushort *)((undefined4 *)*piVar1 + 7) & 4) == 0)) {
      iVar5 = FUN_000480a0((undefined4 *)*piVar1,param_1,2,0);
      if ((short)iVar5 == 0) goto LAB_00052edc;
    }
    uVar6 = melee_rand('\0');
    if ((uVar6 & 3) != 0) {
      *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) | 0x10;
    }
  }
LAB_00052edc:
  *piVar1 = 0;
LAB_00052ee2:
  if (((*param_2 != 0) && (iVar3 = *(int *)(*param_2 + 0x3f), iVar3 != 0)) &&
     ((*(ushort *)(iVar3 + 0x29) & 0x20) == 0)) {
    if ((*(ushort *)(iVar3 + 0x29) >> 8 & 0x20) == 0) {
      *(undefined1 *)((int)param_2 + 7) = 0;
    }
    else {
      *(undefined1 *)((int)param_2 + 7) = 2;
    }
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  return;
}

/* ---- FUN_00052f30 @ 0x00052f30  size=224 ---- */
void FUN_00052f30(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((*(ushort *)(param_1 + 0x1c) & 8) != 0) {
    *(code **)(param_1 + 0x14) = FUN_00053020;
  }
  if (2 < *(ushort *)(param_1 + 0x20)) {
    ship_add_energy(iVar1,'\x02' - *(char *)(param_1 + 0x20));
    play_sfx(*(ushort *)(iVar1 + 0x56),1);
  }
  if ((*(ushort *)(iVar1 + 0x17) & 0x10) == 0) {
    *(undefined1 *)(iVar1 + 0x1a) = 0;
  }
  else if ((int)*(char *)(iVar1 + 0x1a) % 6 == 0) {
    cVar2 = ship_add_energy(iVar1,-2);
    if ((cVar2 != '\0') && (*(char *)(iVar1 + 0x1a) == '\0')) {
      *(undefined1 *)(iVar1 + 0x1a) = *(undefined1 *)(iVar1 + 0x27);
      play_sfx(*(ushort *)(iVar1 + 0x54),1);
    }
  }
  if (*(char *)(iVar1 + 0x1a) == '\0') {
    entity_set_sprite_set(param_1,0x47);
    *(undefined2 *)(param_1 + 0x20) = 1;
    return;
  }
  entity_set_sprite_set(param_1,0x49);
  if (*(char *)(iVar1 + 0x19) == '\0') {
    *(undefined1 *)(iVar1 + 0x19) = 1;
  }
  *(undefined2 *)(param_1 + 0x20) = 2;
  return;
}

/* ---- FUN_00053010 @ 0x00053010  size=1 ---- */
void FUN_00053010(void)

{
  return;
}

/* ---- FUN_00053020 @ 0x00053020  size=458 ---- */
void FUN_00053020(int param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5,
                 int param_6)

{
  int iVar1;
  longlong lVar2;
  longlong lVar3;
  byte bVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  
  if ((((1 < *(ushort *)(param_1 + 0x20)) && ((*(ushort *)(param_2 + 0x1c) >> 8 & 4) != 0)) &&
      (*(char *)(param_2 + 0x22) != '\0')) && (*(int *)(param_1 + 0x3f) != 0)) {
    if ((int)(uint)*(byte *)(param_2 + 0x22) <= (int)*(char *)(*(int *)(param_1 + 0x3f) + 0x2d)) {
      uVar5 = vec_angle_from_xy(param_6 - *(int *)(param_1 + 0x3b),
                                param_5 - *(int *)(param_1 + 0x37));
      bVar4 = (char)uVar5 - *(char *)(param_2 + 0x26);
      if ((0x40 < bVar4) && (bVar4 < 0xc0)) {
        *(ushort *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) + (ushort)*(byte *)(param_2 + 0x22)
        ;
        *(char *)(param_2 + 0x1e) = *(char *)(param_2 + 0x1e) + -0x80;
        *(char *)(param_2 + 0x26) = *(char *)(param_2 + 0x26) + -0x80;
        lVar2 = (longlong)*(int *)(param_2 + 0x27) * (longlong)DAT_000c2520;
        uVar5 = (uint)lVar2;
        lVar3 = (longlong)*(int *)(param_2 + 0x2b) * (longlong)DAT_000c2420;
        uVar6 = (uint)lVar3;
        iVar7 = ((uVar5 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) +
                (uint)((uVar5 >> 0xf & 1) != 0)) -
                ((uVar6 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10) +
                (uint)((uVar6 >> 0xf & 1) != 0));
        *(int *)(param_2 + 0x27) = iVar7;
        uVar5 = (uint)((longlong)iVar7 * (longlong)DAT_000c2420);
        lVar2 = (longlong)*(int *)(param_2 + 0x2b) * (longlong)DAT_000c2520;
        uVar6 = (uint)lVar2;
        iVar1 = (uVar6 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) +
                (uint)((uVar6 >> 0xf & 1) != 0) +
                (uVar5 >> 0x10 |
                (int)((ulonglong)((longlong)iVar7 * (longlong)DAT_000c2420) >> 0x20) << 0x10) +
                (uint)((uVar5 >> 0xf & 1) != 0);
        *(undefined4 *)(param_2 + 0x43) = 0;
        *(int *)(param_2 + 0x3b) = *(int *)(param_2 + 0x3b) + iVar1;
        *(int *)(param_2 + 0x2b) = iVar1;
        *(byte *)(param_2 + 0x1d) = *(byte *)(param_2 + 0x1d) & 0xfe;
        *(int *)(param_2 + 0x37) = *(int *)(param_2 + 0x37) + iVar7;
        *(byte *)(param_2 + 0x1c) = *(byte *)(param_2 + 0x1c) ^ 3;
      }
      *(byte *)(param_2 + 0x1c) = *(byte *)(param_2 + 0x1c) | 0x80;
      return;
    }
    *(undefined2 *)(param_1 + 0x20) = 1;
    entity_set_sprite_set(param_1,0x47);
    *(char *)(param_2 + 0x22) =
         *(char *)(param_2 + 0x22) - *(char *)(*(int *)(param_1 + 0x3f) + 0x2d);
    *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x2d) = 0;
    ship_on_hit(param_1,param_2);
    return;
  }
  ship_on_hit(param_1,param_2);
  return;
}

/* ---- FUN_000531f0 @ 0x000531f0  size=16 ---- */
undefined4 FUN_000531f0(char param_1)

{
  if (param_1 != '\0') {
    return 8;
  }
  return 4;
}

/* ---- FUN_00053200 @ 0x00053200  size=47 ---- */
void FUN_00053200(int param_1)

{
  undefined4 uVar1;
  
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1e) = 6;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x28) = 2;
  uVar1 = FUN_000531f0('\x01');
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2b) = (char)uVar1;
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2c) = (char)uVar1;
  return;
}

/* ---- FUN_00053240 @ 0x00053240  size=176 ---- */
undefined4 FUN_00053240(int param_1,int *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int local_30;
  undefined4 local_2c;
  ushort local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  undefined1 local_1e;
  undefined2 local_1d;
  code *local_1b;
  undefined2 local_17;
  undefined1 local_15;
  undefined1 local_14;
  
  local_30 = *(int *)(param_1 + 0x37);
  local_2c = *(undefined4 *)(param_1 + 0x3b);
  local_1e = *(undefined1 *)(param_1 + 0x1e);
  local_26 = 0x5a;
  local_24 = 100;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_20 = 4;
  local_1d = 0xf;
  local_22 = 1;
  local_1b = (code *)((*(ushort *)(param_1 + 0x1c) & 0xff) & 0xffffff04);
  if ((*(ushort *)(param_1 + 0x1c) & 4) != 0) {
    local_1b = FUN_00053530;
  }
  local_17 = 1;
  local_15 = *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x4c);
  local_14 = 0;
  puVar2 = weapon_spawn_missile(&local_30);
  *param_2 = (int)puVar2;
  *(undefined1 *)((int)puVar2 + 0x23) = 0;
  iVar1 = *param_2;
  *(undefined1 *)(iVar1 + 0x24) = 0;
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

/* ---- FUN_000532f0 @ 0x000532f0  size=568 ---- */
void FUN_000532f0(int param_1)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 *puVar7;
  short sVar8;
  ushort uVar9;
  int local_64;
  undefined4 local_60;
  ushort local_5c;
  short local_5a;
  undefined2 local_58;
  undefined2 local_56;
  undefined2 local_54;
  undefined1 local_52;
  undefined2 local_51;
  undefined4 local_4f;
  undefined2 local_4b;
  undefined1 local_49;
  undefined1 local_48;
  int local_44;
  int local_40;
  uint local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  uint local_28;
  int local_24;
  int local_20;
  char local_1c;
  
  local_24 = *(int *)(param_1 + 0x3f);
  local_1c = '\0';
  local_20 = *(int *)(local_24 + 0x12);
  local_44 = melee_object_last();
  do {
    do {
      do {
        iVar3 = local_44;
        if (iVar3 == 0) {
          return;
        }
        if (iVar3 == 0) {
          local_44 = 0;
        }
        else {
          local_44 = *(int *)(iVar3 + 4);
        }
      } while ((local_24 == *(int *)(iVar3 + 0x3f)) || ((*(ushort *)(iVar3 + 0x1c) & 0x50) != 0));
      cVar2 = entity_get_class(iVar3);
      if ((cVar2 == '\x03') && (cVar2 = entity_get_color(iVar3), cVar2 == '\0')) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
    } while (!bVar1);
    local_2c = *(int *)(local_20 + 0x37);
    local_40 = *(int *)(local_20 + 0x3b);
    iVar4 = *(int *)(iVar3 + 0x37);
    iVar5 = *(int *)(iVar3 + 0x3b);
    vec_get(iVar3 + 0x26,&local_30,&local_34);
    for (uVar9 = 1; iVar3 = local_40, uVar9 < 6; uVar9 = uVar9 + 1) {
      uVar6 = coord_delta_wrap_x(iVar4 - local_2c);
      local_28 = uVar6;
      local_3c = coord_delta_wrap_y(iVar5 - iVar3);
      local_38 = (int)((uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f)) >> 0x10;
      iVar3 = (int)((local_3c ^ (int)local_3c >> 0x1f) - ((int)local_3c >> 0x1f)) >> 0x10;
      if ((uint)(iVar3 * iVar3 + local_38 * local_38) <= (uint)uVar9 * (uint)uVar9 * 0x6400) break;
      iVar4 = coord_wrap_x(local_30 + iVar4);
      iVar5 = coord_wrap_y(local_34 + iVar5);
    }
    if (uVar9 < 6) {
      if (local_1c == '\0') {
        cVar2 = ship_add_energy(local_24,-2);
        if (cVar2 == '\0') {
          return;
        }
        play_sfx(*(ushort *)(local_24 + 0x54),1);
        *(undefined1 *)(local_24 + 0x1a) = *(undefined1 *)(local_24 + 0x27);
        local_1c = '\x01';
      }
      local_64 = *(int *)(local_20 + 0x37);
      local_60 = *(undefined4 *)(local_20 + 0x3b);
      uVar6 = vec_angle_from_xy(local_3c,local_28);
      iVar3 = local_24;
      local_52 = (undefined1)uVar6;
      local_58 = 0x50;
      local_56 = 1;
      local_54 = 1;
      local_51 = 5;
      local_4f = 0;
      local_4b = 1;
      local_5c = *(ushort *)(local_20 + 0x1c) & 3 | 0x100;
      local_49 = 0x1c;
      local_48 = 0;
      for (sVar8 = 0; sVar8 < 0x28; sVar8 = sVar8 + 0x14) {
        local_5a = sVar8;
        puVar7 = weapon_spawn_missile(&local_64);
        *(int *)((int)puVar7 + 0x3f) = iVar3;
        melee_object_append((int)puVar7);
      }
    }
  } while( true );
}

/* ---- FUN_00053530 @ 0x00053530  size=87 ---- */
void FUN_00053530(int param_1)

{
  int iVar1;
  byte local_c [4];
  
  local_c[0] = *(byte *)(param_1 + 0x1e);
  if (*(char *)(param_1 + 0x23) == '\0') {
    iVar1 = FUN_00049660(param_1,(char *)local_c);
    if (0 < iVar1) {
      *(byte *)(param_1 + 0x1e) = local_c[0];
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
    }
    *(undefined1 *)(param_1 + 0x23) = 0;
  }
  else {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
  }
  vec_set_polar((byte *)(param_1 + 0x26),0xc80000,local_c[0]);
  return;
}

/* ---- FUN_00053590 @ 0x00053590  size=70 ---- */
undefined4 FUN_00053590(undefined4 *param_1,int *param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *(int *)((int)param_1 + 0x3f);
  if ((*(char *)(iVar1 + 0x1a) == '\0') &&
     (((param_2[4] != 0 && (*(ushort *)((int)param_2 + 0x15) < 3)) ||
      ((*param_2 != 0 && (*(ushort *)((int)param_2 + 5) < 5)))))) {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 0x10;
  }
  else {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) & 0xef;
  }
  param_2[4] = 0;
  uVar2 = FUN_00048c00(param_1,(int)param_2,param_3);
  return uVar2;
}

/* ---- FUN_000535e0 @ 0x000535e0  size=1 ---- */
void FUN_000535e0(void)

{
  return;
}

/* ---- FUN_000535f0 @ 0x000535f0  size=36 ---- */
void FUN_000535f0(int param_1)

{
  if (((*(ushort *)(*(int *)(param_1 + 0x3f) + 0x17) & 0x10) != 0) &&
     (*(char *)(*(int *)(param_1 + 0x3f) + 0x1a) == '\0')) {
    FUN_000532f0(param_1);
  }
  return;
}

/* ---- FUN_00053620 @ 0x00053620  size=8 ---- */
void FUN_00053620(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x22) = 3;
  return;
}

/* ---- FUN_00053630 @ 0x00053630  size=3 ---- */
undefined1 FUN_00053630(void)

{
  return 0x28;
}

/* ---- FUN_00053650 @ 0x00053650  size=82 ---- */
void FUN_00053650(int param_1)

{
  int iVar1;
  byte local_10 [4];
  
  if (*(char *)(param_1 + 0x23) == '\0') {
    local_10[0] = *(byte *)(param_1 + 0x1e);
    iVar1 = FUN_00049660(param_1,(char *)local_10);
    if (0 < iVar1) {
      *(byte *)(param_1 + 0x1e) = local_10[0];
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
      vec_set_polar((byte *)(param_1 + 0x26),0x400000,local_10[0]);
    }
    *(undefined1 *)(param_1 + 0x23) = 1;
  }
  else {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
  }
  return;
}

/* ---- FUN_000536b0 @ 0x000536b0  size=207 ---- */
void FUN_000536b0(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int local_34;
  undefined4 local_30;
  ushort local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  undefined2 local_26;
  short local_24;
  char local_22;
  undefined2 local_21;
  code *local_1f;
  undefined2 local_1b;
  undefined1 local_19;
  undefined1 local_18;
  
  uVar1 = *(undefined4 *)(param_1 + 0x3f);
  local_34 = *(int *)(param_1 + 0x37);
  local_30 = *(undefined4 *)(param_1 + 0x3b);
  local_22 = *(char *)(param_1 + 0x1e) + -0x80;
  local_2c = *(ushort *)(param_1 + 0x1c) & 3 | 0x8000;
  local_26 = 1;
  local_2a = 0x41;
  local_28 = 0x20;
  local_24 = (*(char *)(*(int *)(param_1 + 0x3f) + 0x1c) != '\0') + 2;
  local_1f = FUN_00053650;
  local_21 = 0x1e;
  local_18 = 0;
  local_1b = 10;
  local_19 = 0x4c;
  puVar2 = weapon_spawn_missile(&local_34);
  *(undefined1 *)((int)puVar2 + 0x23) = 1;
  *(undefined4 *)((int)puVar2 + 0x3f) = uVar1;
  melee_object_append((int)puVar2);
  return;
}

/* ---- FUN_00053780 @ 0x00053780  size=16 ---- */
void FUN_00053780(undefined4 *param_1,int *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  FUN_00048c00(param_1,(int)param_2,param_3);
  iVar2 = *(int *)((int)param_1 + 0x3f);
  *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xef;
  if (((*(char *)(iVar2 + 0x1a) == '\0') && (iVar3 = *param_2, iVar3 != 0)) &&
     (*(ushort *)((int)param_2 + 5) < 0x19)) {
    cVar1 = *(char *)((int)param_1 + 0x26);
    uVar4 = vec_angle_from_xy(*(int *)(iVar3 + 0x33) - *(int *)((int)param_1 + 0x33),
                              *(int *)(iVar3 + 0x2f) - *(int *)((int)param_1 + 0x2f));
    if ((((int)(((uVar4 & 0xff) - (*(byte *)((int)param_1 + 0x1e) + 0x80)) + 0x40) < 0x81) &&
        ((*(ushort *)((int)param_2 + 5) < 9 ||
         ((byte)(((char)uVar4 - *(char *)(*param_2 + 0x26)) - 0x40U) < 0x81)))) &&
       (((*(ushort *)(iVar2 + 0x17) & 0x140) == 0 ||
        ((byte)(((char)uVar4 - (cVar1 + -0x80)) + 0x40U) < 0x81)))) {
      *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 0x10;
    }
  }
  return;
}

/* ---- FUN_00053850 @ 0x00053850  size=171 ---- */
undefined4 FUN_00053850(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int local_2c;
  undefined4 local_28;
  ushort local_24;
  undefined2 local_22;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined1 local_1a;
  undefined2 local_19;
  undefined4 local_17;
  undefined2 local_13;
  undefined1 local_11;
  undefined1 local_10;
  
  local_2c = *(int *)(param_1 + 0x37);
  local_28 = *(undefined4 *)(param_1 + 0x3b);
  local_1a = *(undefined1 *)(param_1 + 0x1e);
  local_24 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_1e = 1;
  local_1c = 1;
  local_22 = 0x36;
  local_20 = 0x78;
  local_17 = 0;
  local_19 = 10;
  local_13 = 2;
  local_11 = 6;
  local_10 = 0;
  puVar1 = weapon_spawn_missile(&local_2c);
  *param_2 = puVar1;
  return CONCAT31((int3)((uint)puVar1 >> 8),1);
}

/* ---- FUN_00053900 @ 0x00053900  size=83 ---- */
void FUN_00053900(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-3);
    if (cVar2 != '\0') {
      play_sfx(0xebf,1);
      FUN_000536b0(param_1);
      *(undefined1 *)(iVar1 + 0x1a) = DAT_000c3557;
    }
  }
  return;
}

/* ---- FUN_00053960 @ 0x00053960  size=8 ---- */
void FUN_00053960(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1d) = 0x3c;
  return;
}

/* ---- FUN_00053970 @ 0x00053970  size=3 ---- */
undefined1 FUN_00053970(void)

{
  return 0x1e;
}
