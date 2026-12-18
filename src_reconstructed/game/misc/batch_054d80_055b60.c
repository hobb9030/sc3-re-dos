/* ==================================================================
 * src_reconstructed/game/misc/batch_054d80_055b60.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00054d80@00054d80, FUN_00054e20@00054e20, FUN_00054ed0@00054ed0, FUN_00054f80@00054f80, FUN_00054fe0@00054fe0, FUN_00055100@00055100, FUN_00055110@00055110, FUN_00055130@00055130, FUN_000551c0@000551c0, FUN_00055270@00055270, FUN_000553a0@000553a0, FUN_000553c0@000553c0, FUN_000553f0@000553f0, FUN_00055470@00055470, FUN_00055490@00055490, FUN_000554c0@000554c0, FUN_000556c0@000556c0, FUN_00055710@00055710, FUN_00055740@00055740, FUN_00055760@00055760, FUN_00055780@00055780, FUN_00055890@00055890, FUN_00055930@00055930, FUN_00055b50@00055b50, FUN_00055b60@00055b60
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00054d80 @ 0x00054d80  size=155 ---- */
void FUN_00054d80(int param_1)

{
  undefined4 *puVar1;
  int local_34;
  undefined4 local_30;
  ushort local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  char local_22;
  undefined2 local_21;
  code *local_1f;
  undefined2 local_1b;
  undefined1 local_19;
  undefined1 local_18;
  
  local_22 = *(char *)(param_1 + 0x1e) + -0x80;
  local_2a = 0x15;
  local_28 = 0x32;
  local_26 = 1;
  local_24 = 0;
  local_1b = 0;
  local_2c = *(ushort *)(param_1 + 0x1c) & 3 | 0x8100;
  local_1f = FUN_00054c80;
  local_21 = 0x50;
  local_34 = *(int *)(param_1 + 0x37);
  local_30 = *(undefined4 *)(param_1 + 0x3b);
  local_19 = 0x56;
  local_18 = 0;
  puVar1 = weapon_spawn_missile(&local_34);
  puVar1[5] = FUN_00054cd0;
  *(undefined4 *)((int)puVar1 + 0x3f) = *(undefined4 *)(param_1 + 0x3f);
  melee_object_append((int)puVar1);
  return;
}

/* ---- FUN_00054e20 @ 0x00054e20  size=165 ---- */
undefined4 FUN_00054e20(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int local_24;
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  ushort local_14;
  undefined2 local_12;
  byte local_10;
  undefined1 local_f;
  
  local_10 = *(byte *)(param_1 + 0x1e);
  local_24 = *(int *)(param_1 + 0x37);
  local_20 = *(undefined4 *)(param_1 + 0x3b);
  local_1c = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_10 + 0x40) & 0xff) * 4) *
                   0x4200000) >> 0x10 |
             (int)((ulonglong)
                   ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_10 + 0x40) & 0xff) * 4) *
                   0x4200000) >> 0x20) << 0x10;
  local_18 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_10 * 4) * 0x4200000) >> 0x10 |
             (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_10 * 4) * 0x4200000)
                  >> 0x20) << 0x10;
  local_14 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_f = 10;
  local_12 = 0x27;
  puVar1 = weapon_spawn_laser(&local_24);
  *param_2 = puVar1;
  return 1;
}

/* ---- FUN_00054ed0 @ 0x00054ed0  size=93 ---- */
void FUN_00054ed0(undefined4 *param_1,int *param_2,int param_3)

{
  int iVar1;
  ushort local_10;
  
  iVar1 = param_2[4];
  if ((iVar1 != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
    local_10 = *(ushort *)(iVar1 + 0x1c) & 0x400;
    if ((local_10 == 0) || ((*(ushort *)(iVar1 + 0x1c) >> 8 & 0x40) != 0)) {
      *(undefined1 *)((int)param_2 + 0x17) = 0;
    }
    else {
      *(undefined1 *)((int)param_2 + 0x17) = 1;
    }
  }
  *(undefined1 *)((int)param_2 + 7) = 0;
  FUN_00048c00(param_1,(int)param_2,param_3);
  iVar1 = *(int *)((int)param_1 + 0x3f);
  if ((((*(char *)(iVar1 + 0x1a) == '\0') && (*param_2 != 0)) &&
      (*(ushort *)((int)param_2 + 5) < 0xd)) &&
     (((*(byte *)(iVar1 + 0x16) & 3) != 0 &&
      (*(char *)(iVar1 + 0x2e) / '\x02' <= *(char *)(iVar1 + 0x2d))))) {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 0x10;
  }
  else {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) & 0xef;
  }
  return;
}

/* ---- FUN_00054f80 @ 0x00054f80  size=81 ---- */
void FUN_00054f80(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-2);
    if (cVar2 != '\0') {
      play_sfx(0xeca,1);
      FUN_00054d80(param_1);
      *(undefined1 *)(iVar1 + 0x1a) = *(undefined1 *)(iVar1 + 0x27);
    }
  }
  return;
}

/* ---- FUN_00054fe0 @ 0x00054fe0  size=284 ---- */
void FUN_00054fe0(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  char local_1c [4];
  
  if ((*(ushort *)(param_1 + 0x1c) & 8) != 0) {
    local_1c[0] = *(char *)(param_1 + 0x1e);
    iVar1 = FUN_00049660(param_1,local_1c);
    if (-1 < iVar1) {
      iVar1 = *(int *)(param_1 + 0x43);
      iVar6 = 0;
      do {
        do {
          uVar2 = melee_rand('\0');
          iVar3 = coord_wrap_x(((int)(short)uVar2 % 0x640) * 0x10000 +
                               *(int *)(iVar1 + 0x2f) + -0x3200000);
          *(int *)(param_1 + 0x2f) = iVar3;
          uVar2 = melee_rand('\0');
          iVar3 = coord_wrap_y(*(int *)(iVar1 + 0x33) + -0x3200000 +
                               ((int)(short)uVar2 % 0x640) * 0x10000);
          *(int *)(param_1 + 0x33) = iVar3;
          *(undefined4 *)(param_1 + 0x37) = *(undefined4 *)(param_1 + 0x2f);
          *(undefined4 *)(param_1 + 0x3b) = *(undefined4 *)(param_1 + 0x33);
          uVar2 = coord_delta_wrap_x(*(int *)(iVar1 + 0x2f) - *(int *)(param_1 + 0x2f));
          uVar4 = coord_delta_wrap_y(*(int *)(iVar1 + 0x33) - *(int *)(param_1 + 0x33));
          uVar2 = vec_angle_from_xy(uVar4,uVar2);
          iVar6 = iVar6 + 1;
          *(char *)(param_1 + 0x1e) = (char)(((int)((uVar2 & 0xffff) + 8) >> 4) << 4);
          if (0xff < iVar6) goto LAB_000550d9;
          uVar5 = FUN_00050550(param_1);
        } while ((char)uVar5 != '\0');
        uVar5 = FUN_00050700(param_1);
      } while ((char)uVar5 != '\0');
LAB_000550d9:
      *(undefined4 *)(param_1 + 0x43) = 0;
      *(undefined4 *)(param_1 + 0x37) = *(undefined4 *)(param_1 + 0x2f);
      *(undefined4 *)(param_1 + 0x3b) = *(undefined4 *)(param_1 + 0x33);
    }
    *(undefined4 *)(*(int *)(param_1 + 0x3f) + 0x2f) = 0;
  }
  return;
}

/* ---- FUN_00055100 @ 0x00055100  size=8 ---- */
void FUN_00055100(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x23) = 1;
  return;
}

/* ---- FUN_00055110 @ 0x00055110  size=3 ---- */
undefined1 FUN_00055110(void)

{
  return 0x14;
}

/* ---- FUN_00055130 @ 0x00055130  size=134 ---- */
undefined4 FUN_00055130(int param_1,undefined4 *param_2)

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
  code *local_17;
  undefined2 local_13;
  undefined1 local_11;
  undefined1 local_10;
  
  local_2c = *(int *)(param_1 + 0x37);
  local_28 = *(undefined4 *)(param_1 + 0x3b);
  local_1a = *(undefined1 *)(param_1 + 0x1e);
  local_1e = 100;
  local_1c = 4;
  local_19 = 4;
  local_22 = 0;
  local_20 = 0;
  local_24 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_17 = FUN_000553c0;
  local_13 = 0;
  local_11 = 0x58;
  local_10 = 0;
  puVar1 = weapon_spawn_missile(&local_2c);
  *param_2 = puVar1;
  puVar1[5] = FUN_00055490;
  return CONCAT31((int3)((uint)puVar1 >> 8),1);
}

/* ---- FUN_000551c0 @ 0x000551c0  size=172 ---- */
void FUN_000551c0(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int local_30;
  undefined4 local_2c;
  ushort local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  char local_1e;
  undefined2 local_1d;
  code *local_1b;
  undefined2 local_17;
  undefined1 local_15;
  undefined1 local_14;
  
  uVar1 = *(undefined4 *)(param_1 + 0x3f);
  local_30 = *(int *)(param_1 + 0x37);
  local_2c = *(undefined4 *)(param_1 + 0x3b);
  local_1e = *(char *)(param_1 + 0x1e) + -0x80;
  local_24 = 0;
  local_20 = 6;
  local_17 = 0;
  local_26 = 100;
  local_22 = 100;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x2000;
  local_1b = FUN_000553f0;
  local_1d = 200;
  local_15 = 0x59;
  local_14 = 0;
  puVar2 = weapon_spawn_missile(&local_30);
  puVar2[5] = FUN_000554c0;
  puVar2[4] = FUN_00055710;
  *(undefined1 *)((int)puVar2 + 0x23) = 0;
  *(undefined4 *)((int)puVar2 + 0x3f) = uVar1;
  iVar3 = melee_object_first();
  melee_object_insert_before((int)puVar2,iVar3);
  return;
}

/* ---- FUN_00055270 @ 0x00055270  size=168 ---- */
void FUN_00055270(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  iVar3 = *(int *)((int)param_1 + 0x3f);
  piVar1 = param_2 + 4;
  if ((*piVar1 != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
    iVar4 = *piVar1;
    if ((*(ushort *)(iVar4 + 0x1c) >> 8 & 4) == 0) {
      *(undefined1 *)((int)param_2 + 0x17) = 0;
    }
    else if ((*(char *)(iVar4 + 0x22) != '\0') || ((*(ushort *)(iVar4 + 0x1c) >> 8 & 0x40) != 0)) {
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
    }
  }
  if ((*param_2 != 0) && ((*(ushort *)(*(int *)(*param_2 + 0x3f) + 0x29) & 0x20) == 0)) {
    *(undefined1 *)((int)param_2 + 7) = 0;
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef;
  if (((*(char *)(iVar3 + 0x1a) == '\0') && (*param_2 != 0)) &&
     (*(ushort *)((int)param_2 + 5) < 0x32)) {
    uVar5 = coord_delta_wrap_x(*(int *)((int)param_1 + 0x37) - *(int *)(*param_2 + 0x37));
    uVar6 = coord_delta_wrap_y(*(int *)((int)param_1 + 0x3b) - *(int *)(*param_2 + 0x3b));
    uVar5 = vec_angle_from_xy(uVar6,uVar5);
    if (((*(ushort *)((int)param_2 + 5) < 0xf) ||
        ((int)(((uVar5 & 0xff) - (uint)*(byte *)(*param_2 + 0x26)) + 0x20) < 0x40)) &&
       ((int)(((uVar5 & 0xff) - (uint)*(byte *)((int)param_1 + 0x1e)) + 0x20) < 0x40)) {
      *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) | 0x10;
    }
  }
  return;
}

/* ---- FUN_000553a0 @ 0x000553a0  size=27 ---- */
void FUN_000553a0(int param_1)

{
  if ((*(ushort *)(param_1 + 0x1c) & 8) != 0) {
    *(code **)(param_1 + 0x14) = FUN_00055470;
  }
  return;
}

/* ---- FUN_000553c0 @ 0x000553c0  size=45 ---- */
void FUN_000553c0(int param_1)

{
  int iVar1;
  
  if ((*(int *)(param_1 + 0x3f) != 0) &&
     (iVar1 = *(int *)(*(int *)(param_1 + 0x3f) + 0x12), iVar1 != 0)) {
    *(undefined4 *)(param_1 + 0x37) = *(undefined4 *)(iVar1 + 0x37);
    *(undefined4 *)(param_1 + 0x3b) = *(undefined4 *)(iVar1 + 0x3b);
    *(undefined1 *)(param_1 + 0x1e) =
         *(undefined1 *)(*(int *)(*(int *)(param_1 + 0x3f) + 0x12) + 0x1e);
  }
  return;
}

/* ---- FUN_000553f0 @ 0x000553f0  size=117 ---- */
void FUN_000553f0(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x43);
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0x26) = *(undefined4 *)(param_1 + 0x26);
    *(undefined4 *)(iVar1 + 0x2a) = *(undefined4 *)(param_1 + 0x2a);
    *(undefined1 *)(iVar1 + 0x2e) = *(undefined1 *)(param_1 + 0x2e);
  }
  if (*(char *)(param_1 + 0x23) == '\0') {
    if (*(ushort *)(param_1 + 0x20) < 0x14) {
      entity_next_frame(param_1);
      *(undefined1 *)(param_1 + 0x23) = 0;
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
      return;
    }
    cVar2 = *(char *)(param_1 + 0x50) + '\x01';
    *(char *)(param_1 + 0x50) = cVar2;
    if ('\x17' < cVar2) {
      *(undefined1 *)(param_1 + 0x50) = 0x14;
    }
    *(undefined1 *)(param_1 + 0x23) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  }
  else {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
  }
  return;
}

/* ---- FUN_00055470 @ 0x00055470  size=22 ---- */
void FUN_00055470(int param_1,int param_2)

{
  ship_on_hit(param_1,param_2);
  return;
}

/* ---- FUN_00055490 @ 0x00055490  size=39 ---- */
void FUN_00055490(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  undefined4 *puVar1;
  
  puVar1 = projectile_impact(param_1,param_2,param_1,param_6,param_5,param_6);
  if (puVar1 != (undefined4 *)0x0) {
    melee_object_free((int)puVar1);
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) & 0xef;
  }
  return;
}

/* ---- FUN_000554c0 @ 0x000554c0  size=507 ---- */
void FUN_000554c0(int param_1,int param_2)

{
  uint uVar1;
  longlong lVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  
  if ((*(int *)(param_1 + 0x3f) != *(int *)(param_2 + 0x3f)) && (*(byte *)(param_2 + 0x22) < 0x65))
  {
    if ((*(char *)(param_1 + 0x25) == '\0') || (param_2 != *(int *)(param_1 + 0x43))) {
      if (param_2 != *(int *)(param_1 + 0x43)) {
        *(undefined1 *)(param_1 + 0x25) = 2;
        uVar4 = melee_rand('\0');
        uVar8 = uVar4 & 0xff;
        uVar7 = *(uint *)(param_2 + 0x2b);
        uVar1 = *(uint *)(param_2 + 0x27);
        *(char *)(param_2 + 0x26) = *(char *)(param_2 + 0x26) + (char)uVar4;
        if (((int)((uVar1 ^ (int)uVar1 >> 0x1f) - ((int)uVar1 >> 0x1f)) < 0x1f40001) &&
           ((int)((uVar7 ^ (int)uVar7 >> 0x1f) - ((int)uVar7 >> 0x1f)) < 0x1f40001)) {
          uVar5 = melee_rand('\0');
          uVar3 = (ushort)uVar5 & 0xfff;
        }
        else {
          uVar5 = melee_rand('\0');
          uVar3 = (ushort)uVar5 & 0x7ff;
        }
        iVar6 = (short)uVar3 + -0x800;
        if (iVar6 < 0) {
          iVar6 = (int)(0x100000000 / (longlong)(iVar6 * -0x10000 >> 10));
        }
        else {
          iVar6 = iVar6 * 0x10000 >> 10;
        }
        if ((*(ushort *)(param_2 + 0x1c) >> 8 & 4) != 0) {
          *(char *)(param_2 + 0x1e) = *(char *)(param_2 + 0x1e) + (char)uVar4;
        }
        uVar4 = (uint)((longlong)(int)uVar1 *
                      (longlong)*(int *)(&DAT_000c2220 + ((ushort)((short)uVar8 + 0x40) & 0xff) * 4)
                      );
        uVar5 = (uint)((longlong)(int)uVar7 * (longlong)*(int *)(&DAT_000c2220 + uVar8 * 4));
        lVar2 = (longlong)
                (int)(((uVar4 >> 0x10 |
                       (int)((ulonglong)
                             ((longlong)(int)uVar1 *
                             (longlong)
                             *(int *)(&DAT_000c2220 + ((ushort)((short)uVar8 + 0x40) & 0xff) * 4))
                            >> 0x20) << 0x10) + (uint)((uVar4 >> 0xf & 1) != 0)) -
                     ((uVar5 >> 0x10 |
                      (int)((ulonglong)
                            ((longlong)(int)uVar7 * (longlong)*(int *)(&DAT_000c2220 + uVar8 * 4))
                           >> 0x20) << 0x10) + (uint)((uVar5 >> 0xf & 1) != 0))) * (longlong)iVar6;
        uVar4 = (uint)lVar2;
        *(uint *)(param_2 + 0x27) =
             (uVar4 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) +
             (uint)((uVar4 >> 0xf & 1) != 0);
        uVar4 = (uint)((longlong)(int)uVar1 * (longlong)*(int *)(&DAT_000c2220 + uVar8 * 4));
        uVar5 = (uint)((longlong)(int)uVar7 *
                      (longlong)*(int *)(&DAT_000c2220 + ((ushort)((short)uVar8 + 0x40) & 0xff) * 4)
                      );
        lVar2 = (longlong)
                (int)((uVar5 >> 0x10 |
                      (int)((ulonglong)
                            ((longlong)(int)uVar7 *
                            (longlong)
                            *(int *)(&DAT_000c2220 + ((ushort)((short)uVar8 + 0x40) & 0xff) * 4)) >>
                           0x20) << 0x10) + (uint)((uVar5 >> 0xf & 1) != 0) +
                     (uVar4 >> 0x10 |
                     (int)((ulonglong)
                           ((longlong)(int)uVar1 * (longlong)*(int *)(&DAT_000c2220 + uVar8 * 4)) >>
                          0x20) << 0x10) + (uint)((uVar4 >> 0xf & 1) != 0)) * (longlong)iVar6;
        uVar7 = (uint)lVar2;
        *(uint *)(param_2 + 0x2b) =
             (uVar7 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) +
             (uint)((uVar7 >> 0xf & 1) != 0);
        if (((*(ushort *)(param_2 + 0x1c) >> 8 & 4) != 0) || (*(short *)(param_2 + 0x20) == 1)) {
          entity_take_damage(param_2,*(char *)(param_1 + 0x22));
          if (*(char *)(param_2 + 0x1f) != '\0') {
            *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x80;
          }
          uVar7 = *(byte *)(param_1 + 0x22) / 2 + 0xe76;
          uVar3 = (ushort)uVar7;
          if (0xe78 < uVar7) {
            uVar3 = 0xe79;
          }
          play_sfx(uVar3,1);
        }
        *(int *)(param_1 + 0x43) = param_2;
        *(undefined4 *)(param_1 + 0x26) = *(undefined4 *)(param_2 + 0x26);
        *(undefined4 *)(param_1 + 0x2a) = *(undefined4 *)(param_2 + 0x2a);
        *(undefined1 *)(param_1 + 0x2e) = *(undefined1 *)(param_2 + 0x2e);
      }
    }
    else {
      *(char *)(param_1 + 0x25) = *(char *)(param_1 + 0x25) + '\x01';
    }
  }
  return;
}

/* ---- FUN_000556c0 @ 0x000556c0  size=78 ---- */
void FUN_000556c0(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-5);
    if (cVar2 != '\0') {
      play_sfx(*(ushort *)(iVar1 + 0x54),1);
      FUN_000551c0(param_1);
      *(undefined1 *)(iVar1 + 0x1a) = 7;
    }
  }
  return;
}

/* ---- FUN_00055710 @ 0x00055710  size=34 ---- */
void FUN_00055710(int param_1)

{
  char cVar1;
  
  if ((*(char *)(param_1 + 0x25) != '\0') &&
     (cVar1 = *(char *)(param_1 + 0x25) + -1, *(char *)(param_1 + 0x25) = cVar1, cVar1 == '\0')) {
    *(undefined4 *)(param_1 + 0x43) = 0;
    vec_zero((undefined1 *)(param_1 + 0x26));
  }
  return;
}

/* ---- FUN_00055740 @ 0x00055740  size=26 ---- */
void FUN_00055740(int param_1)

{
  int iVar1;
  
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x24) = 8;
  iVar1 = *(int *)(param_1 + 0x3f);
  *(undefined1 *)(iVar1 + 0x2e) = 0x18;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x2d) = *(undefined1 *)(iVar1 + 0x2e);
  return;
}

/* ---- FUN_00055760 @ 0x00055760  size=3 ---- */
undefined1 FUN_00055760(void)

{
  return 10;
}

/* ---- FUN_00055780 @ 0x00055780  size=261 ---- */
undefined4 FUN_00055780(int param_1,undefined4 *param_2)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  int local_30;
  int local_2c;
  ushort local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  short local_20;
  byte local_1e;
  undefined2 local_1d;
  undefined4 local_1b;
  undefined2 local_17;
  undefined1 local_15;
  undefined1 local_14;
  
  local_1e = *(byte *)(param_1 + 0x1e);
  local_26 = 0x20;
  local_24 = 0x50;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_22 = 1;
  local_17 = 1;
  local_20 = (*(char *)(*(int *)(param_1 + 0x3f) + 0x1c) != '\0') + 1;
  local_1b = 0;
  local_14 = 0;
  local_15 = 0x5b;
  local_1d = 10;
  uVar1 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_1e * 4) * 0x400000) >> 0x10 |
          (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_1e * 4) * 0x400000) >>
               0x20) << 0x10;
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1e + 0x40) & 0xff) * 4) *
                0x400000) >> 0x10 |
          (int)((ulonglong)
                ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1e + 0x40) & 0xff) * 4) *
                0x400000) >> 0x20) << 0x10;
  local_30 = *(int *)(param_1 + 0x37) - uVar1;
  local_2c = *(int *)(param_1 + 0x3b) + uVar2;
  puVar3 = weapon_spawn_missile(&local_30);
  *param_2 = puVar3;
  local_30 = *(int *)(param_1 + 0x37) + uVar1;
  local_2c = *(int *)(param_1 + 0x3b) - uVar2;
  puVar3 = weapon_spawn_missile(&local_30);
  param_2[1] = puVar3;
  return CONCAT31((int3)((uint)puVar3 >> 8),2);
}

/* ---- FUN_00055890 @ 0x00055890  size=147 ---- */
void FUN_00055890(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int local_34;
  undefined4 local_30;
  ushort local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  char local_22;
  undefined2 local_21;
  undefined4 local_1f;
  undefined2 local_1b;
  undefined1 local_19;
  undefined1 local_18;
  
  uVar1 = *(undefined4 *)(param_1 + 0x3f);
  local_34 = *(int *)(param_1 + 0x37);
  local_30 = *(undefined4 *)(param_1 + 0x3b);
  local_22 = *(char *)(param_1 + 0x1e) + -0x80;
  local_28 = 0x78;
  local_26 = 1;
  local_24 = 0;
  local_1b = 0;
  local_2a = 100;
  local_2c = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_1f = 0;
  local_21 = 10;
  local_19 = 0x5c;
  local_18 = 0;
  puVar2 = weapon_spawn_missile(&local_34);
  puVar2[5] = FUN_00055c10;
  *(undefined4 *)((int)puVar2 + 0x3f) = uVar1;
  return;
}

/* ---- FUN_00055930 @ 0x00055930  size=182 ---- */
int * FUN_00055930(undefined4 *param_1,int *param_2,int param_3)

{
  ushort uVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 auStack_70 [9];
  int iStack_49;
  int iStack_45;
  int iStack_41;
  int iStack_3d;
  int iStack_39;
  int iStack_35;
  
  piVar2 = *(int **)((int)param_1 + 0x3f);
  piVar3 = param_2 + 4;
  if ((*piVar3 == 0) || (*(char *)((int)param_2 + 0x17) != '\x02')) goto LAB_000559a3;
  iVar5 = *piVar3;
  if ((*(ushort *)(iVar5 + 0x1c) & 0x400) != 0) {
    if ((*(char *)(iVar5 + 0x22) == '\0') && ((*(ushort *)(iVar5 + 0x1c) >> 8 & 0x40) == 0))
    goto LAB_000559a3;
    uVar1 = *(ushort *)((int)param_2 + 0x15);
    *(ushort *)((int)param_2 + 0x15) = uVar1 >> 1;
    if (uVar1 >> 1 == 0) {
      *(undefined2 *)((int)param_2 + 0x15) = 1;
    }
    if (*(char *)(*piVar3 + 0x22) != '\0') {
      *piVar3 = 0;
      goto LAB_000559a3;
    }
  }
  *(undefined1 *)((int)param_2 + 0x17) = 0;
LAB_000559a3:
  if (((*param_2 != 0) && (iVar5 = *(int *)(*param_2 + 0x3f), iVar5 != 0)) &&
     ((*(ushort *)(iVar5 + 0x29) & 0x20) == 0)) {
    if ((*(ushort *)(iVar5 + 0x29) >> 8 & 0x20) == 0) {
      *(undefined1 *)((int)param_2 + 7) = 0;
    }
    else {
      *(undefined1 *)((int)param_2 + 7) = 2;
    }
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  piVar3 = piVar2;
  if ((*(char *)((int)piVar2 + 0x1a) == '\0') &&
     (*(byte *)((int)piVar2 + 0x16) = *(byte *)((int)piVar2 + 0x16) & 0xef, piVar3 = param_2,
     *param_2 != 0)) {
    piVar3 = (int *)melee_object_first();
    while ((piVar3 != (int *)0x0 &&
           (((*(int *)((int)piVar3 + 0x43) != *param_2 || ((*(ushort *)(piVar3 + 7) & 0x40) == 0))
            || (((*(ushort *)(piVar3 + 7) & 3) != (*(ushort *)(param_1 + 7) & 3) ||
                (*(ushort *)(piVar3 + 8) < 5))))))) {
      if (piVar3 == (int *)0x0) {
        piVar3 = (int *)0x0;
      }
      else {
        piVar3 = (int *)piVar3[2];
      }
    }
    if (piVar3 == (int *)0x0) {
      puVar4 = param_1;
      puVar6 = auStack_70;
      for (iVar5 = 0x14; iVar5 != 0; iVar5 = iVar5 + -1) {
        *puVar6 = *puVar4;
        puVar4 = puVar4 + 1;
        puVar6 = puVar6 + 1;
      }
      *(undefined1 *)puVar6 = *(undefined1 *)puVar4;
      iStack_41 = iStack_41 + iStack_49;
      iStack_3d = iStack_3d + iStack_45;
      iStack_39 = iStack_41;
      iStack_35 = iStack_3d;
      puVar4 = (undefined4 *)FUN_00055890((int)auStack_70);
      piVar3 = (int *)0x0;
      if (puVar4 != (undefined4 *)0x0) {
        if ((*(ushort *)(puVar4 + 7) & 8) != 0) {
          *(undefined4 *)((int)puVar4 + 0x37) = *(undefined4 *)((int)puVar4 + 0x2f);
          *(undefined4 *)((int)puVar4 + 0x3b) = *(undefined4 *)((int)puVar4 + 0x33);
        }
        _DAT_000c21f0 = 4;
        _DAT_000c21f4 = 0xf;
        iVar5 = FUN_000480a0(puVar4,(undefined4 *)*param_2,*(byte *)(puVar4 + 8),
                             *(short *)(&DAT_000c37a8 +
                                       (uint)(byte)(&DAT_000c2828)
                                                   [((int)(uint)(*(ushort *)(param_1 + 7) & 2) >> 1)
                                                    * 5] * 2));
        if ((short)iVar5 != 0) {
          *(byte *)((int)piVar2 + 0x16) = *(byte *)((int)piVar2 + 0x16) | 0x10;
        }
        _DAT_000c21f0 = 0xffffffff;
        _DAT_000c21f4 = 0xffffffff;
        piVar3 = (int *)melee_object_free((int)puVar4);
      }
    }
  }
  return piVar3;
}

/* ---- FUN_00055b50 @ 0x00055b50  size=1 ---- */
void FUN_00055b50(void)

{
  return;
}

/* ---- FUN_00055b60 @ 0x00055b60  size=171 ---- */
void FUN_00055b60(int param_1)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  iVar3 = *(int *)(param_1 + 0x43);
  if (((*(char *)(iVar2 + 0x2b) == '\0') && (*(short *)(*(int *)(iVar2 + 0x12) + 0x20) == 1)) &&
     ((*(ushort *)(*(int *)(iVar2 + 0x12) + 0x1c) & 0x440) == 0x440)) {
    *(undefined2 *)(param_1 + 0x20) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
  }
  if ((iVar3 == 0) || (*(int *)(iVar3 + 0x3f) == 0)) {
    *(undefined2 *)(param_1 + 0x20) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
  }
  else {
    if (*(char *)(iVar2 + 0x27) == '\0') {
      if ((*(byte *)(*(int *)(iVar3 + 0x3f) + 0x16) & 3) != 0) {
        pbVar1 = (byte *)(*(int *)(iVar3 + 0x3f) + 0x16);
        *pbVar1 = *pbVar1 ^ 3;
      }
      *(char *)(iVar2 + 0x27) = *(char *)(iVar2 + 0x27) + '\x01';
    }
    *(undefined4 *)(param_1 + 0x37) = *(undefined4 *)(iVar3 + 0x37);
    *(undefined4 *)(param_1 + 0x3b) = *(undefined4 *)(iVar3 + 0x3b);
    if (*(ushort *)(param_1 + 0x20) < 2) {
      melee_queue_ship_remove((uint)*(ushort *)(iVar3 + 0x1c),0x8a);
    }
  }
  return;
}
