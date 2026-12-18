/* ==================================================================
 * src_reconstructed/game/misc/batch_053990_054cd0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00053990@00053990, FUN_00053a20@00053a20, FUN_00053b90@00053b90, FUN_00053d00@00053d00, FUN_00053d50@00053d50, FUN_00053db0@00053db0, FUN_00053de0@00053de0, FUN_00053e00@00053e00, FUN_00053e90@00053e90, FUN_00053f60@00053f60, FUN_000541c0@000541c0, FUN_00054310@00054310, FUN_000543c0@000543c0, FUN_000545c0@000545c0, FUN_000546f0@000546f0, FUN_00054750@00054750, FUN_00054770@00054770, FUN_00054790@00054790, FUN_00054960@00054960, FUN_00054ab0@00054ab0, FUN_00054b00@00054b00, FUN_00054c40@00054c40, FUN_00054c60@00054c60, FUN_00054c80@00054c80, FUN_00054cd0@00054cd0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00053990 @ 0x00053990  size=142 ---- */
undefined4 FUN_00053990(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int local_30;
  undefined4 local_2c;
  ushort local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  undefined1 local_1e;
  undefined2 local_1d;
  undefined4 local_1b;
  undefined2 local_17;
  undefined1 local_15;
  undefined1 local_14;
  
  local_30 = *(int *)(param_1 + 0x37);
  local_2c = *(undefined4 *)(param_1 + 0x3b);
  local_1e = *(undefined1 *)(param_1 + 0x1e);
  local_24 = 0x78;
  local_22 = 1;
  local_20 = 2;
  local_26 = 0x38;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_1b = 0;
  local_1d = 10;
  local_17 = 3;
  local_15 = 0x4e;
  local_14 = 0;
  puVar1 = weapon_spawn_missile(&local_30);
  *param_2 = puVar1;
  return CONCAT31((int3)((uint)puVar1 >> 8),1);
}

/* ---- FUN_00053a20 @ 0x00053a20  size=355 ---- */
void FUN_00053a20(int param_1,int param_2,char param_3)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  ushort uVar6;
  int iVar7;
  int iVar8;
  short local_24;
  short sStack_22;
  short local_20;
  short sStack_1e;
  uint local_1c;
  uint local_18;
  char local_14;
  
  if ((*(ushort *)(*(int *)(param_1 + 0x3f) + 0x29) & 0x40) == 0) {
    uVar6 = (ushort)(char)(*(char *)(param_1 + 0x26) + -0x80);
    local_18 = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(uVar6 + 0x40) & 0xff) * 4) *
                     0xfa0000) >> 0x10 |
               (int)((ulonglong)
                     ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(uVar6 + 0x40) & 0xff) * 4) *
                     0xfa0000) >> 0x20) << 0x10;
    local_1c = (uint)((longlong)*(int *)(&DAT_000c2220 + (uVar6 & 0xff) * 4) * 0xfa0000) >> 0x10 |
               (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uVar6 & 0xff) * 4) * 0xfa0000)
                    >> 0x20) << 0x10;
    local_14 = param_3;
    while (local_14 = local_14 + -1, local_14 != -1) {
      puVar1 = melee_object_new("ESCAPED CREW");
      ship_add_crew(*(int *)(param_1 + 0x3f),-1);
      melee_object_append((int)puVar1);
      *(undefined1 *)((int)puVar1 + 0x1f) = 1;
      *(undefined2 *)(puVar1 + 7) = 0x4408;
      *(undefined2 *)(puVar1 + 8) = 300;
      entity_set_class((int)puVar1,1);
      entity_set_color((int)puVar1,2);
      puVar1[3] = FUN_00049f30;
      puVar1[5] = FUN_00049fd0;
      *(undefined4 *)((int)puVar1 + 0x3f) = *(undefined4 *)(param_1 + 0x3f);
      *(undefined4 *)((int)puVar1 + 0x43) = *(undefined4 *)(*(int *)(param_2 + 0x3f) + 0x12);
      entity_get_sprite_rect(param_1,&local_24);
      iVar7 = (int)local_20;
      iVar2 = (int)local_24;
      uVar3 = melee_rand('\0');
      iVar8 = (int)sStack_1e;
      iVar4 = (int)sStack_22;
      uVar5 = melee_rand('\0');
      *(uint *)((int)puVar1 + 0x2f) =
           *(int *)(param_1 + 0x2f) + local_18 + ((int)(short)uVar3 % (iVar7 - iVar2)) * 0x10000;
      *(uint *)((int)puVar1 + 0x33) =
           *(int *)(param_1 + 0x33) + local_1c + ((int)(short)uVar5 % (iVar8 - iVar4)) * 0x10000;
    }
  }
  return;
}

/* ---- FUN_00053b90 @ 0x00053b90  size=358 ---- */
void FUN_00053b90(int param_1)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  if ((*(ushort *)(param_1 + 0x1c) & 4) == 0) {
    iVar5 = melee_object_first();
    while (iVar3 = iVar5, iVar3 != 0) {
      if (iVar3 == 0) {
        iVar5 = 0;
      }
      else {
        iVar5 = *(int *)(iVar3 + 8);
      }
      if ((((*(ushort *)(iVar3 + 0x1c) & 4) != 0) &&
          ((*(ushort *)(iVar3 + 0x1c) & 3) != (*(ushort *)(param_1 + 0x1c) & 3))) &&
         ('\x01' < *(char *)(*(int *)(iVar3 + 0x3f) + 0x2b))) {
        uVar6 = coord_delta_wrap_x(*(int *)(iVar3 + 0x37) - *(int *)(param_1 + 0x37));
        iVar7 = (uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f);
        iVar9 = iVar7 >> 0x1f;
        uVar6 = coord_delta_wrap_x(*(int *)(iVar3 + 0x3b) - *(int *)(param_1 + 0x3b));
        iVar8 = (uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f);
        iVar10 = iVar8 >> 0x1f;
        iVar9 = (int)((iVar7 + iVar9 * -4) - (uint)(iVar9 << 1 < 0)) >> 0x12;
        iVar7 = (int)((iVar8 + iVar10 * -4) - (uint)(iVar10 << 1 < 0)) >> 0x12;
        uVar6 = iVar7 * iVar7 + iVar9 * iVar9;
        if (uVar6 < 0x15f91) {
          iVar7 = isqrt32(uVar6);
          iVar7 = (uint)((300 - iVar7) * 8) / 300 + 1;
          iVar8 = (int)*(char *)(*(int *)(iVar3 + 0x3f) + 0x2b);
          if (iVar8 <= iVar7) {
            iVar7 = iVar8 + -1;
          }
          FUN_00053a20(iVar3,param_1,(char)iVar7);
        }
      }
    }
  }
  else {
    puVar4 = melee_object_new("SYREEN CREW GHOST");
    *(undefined4 *)((int)puVar4 + 0x37) = *(undefined4 *)(param_1 + 0x37);
    *(undefined4 *)((int)puVar4 + 0x3b) = *(undefined4 *)(param_1 + 0x3b);
    uVar1 = *(ushort *)(param_1 + 0x1c);
    *(undefined2 *)(puVar4 + 8) = 0;
    puVar4[6] = FUN_00053b90;
    *(ushort *)(puVar4 + 7) = uVar1 & 3 | 0x448;
    uVar2 = *(undefined4 *)(param_1 + 0x3f);
    *(undefined4 *)((int)puVar4 + 0x43) = 0;
    *(undefined4 *)((int)puVar4 + 0x3f) = uVar2;
    melee_object_append((int)puVar4);
  }
  return;
}

/* ---- FUN_00053d00 @ 0x00053d00  size=11 ---- */
void FUN_00053d00(undefined4 *param_1,int *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  FUN_00048c00(param_1,(int)param_2,param_3);
  if (*param_2 != 0) {
    iVar1 = *(int *)(*param_2 + 0x3f);
    iVar2 = *(int *)((int)param_1 + 0x3f);
    if (((((*(ushort *)(iVar1 + 0x29) & 0x40) == 0) && (*(char *)(iVar2 + 0x1a) == '\0')) &&
        ('\x01' < *(char *)(iVar1 + 0x2b))) && (*(ushort *)((int)param_2 + 5) < 0xf)) {
      *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 0x10;
      return;
    }
    *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xef;
  }
  return;
}

/* ---- FUN_00053d50 @ 0x00053d50  size=81 ---- */
void FUN_00053d50(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-5);
    if (cVar2 != '\0') {
      play_sfx(0xec1,1);
      FUN_00053b90(param_1);
      *(undefined1 *)(iVar1 + 0x1a) = *(undefined1 *)(iVar1 + 0x27);
    }
  }
  return;
}

/* ---- FUN_00053db0 @ 0x00053db0  size=33 ---- */
void FUN_00053db0(int param_1)

{
  int iVar1;
  
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x22) = 4;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x27) = 0xe;
  iVar1 = *(int *)(param_1 + 0x3f);
  *(undefined1 *)(iVar1 + 0x2e) = 0x18;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x2d) = *(undefined1 *)(iVar1 + 0x2e);
  return;
}

/* ---- FUN_00053de0 @ 0x00053de0  size=3 ---- */
undefined1 FUN_00053de0(void)

{
  return 0x2a;
}

/* ---- FUN_00053e00 @ 0x00053e00  size=142 ---- */
undefined4 FUN_00053e00(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int local_30;
  undefined4 local_2c;
  ushort local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  undefined1 local_1e;
  undefined2 local_1d;
  undefined4 local_1b;
  undefined2 local_17;
  undefined1 local_15;
  undefined1 local_14;
  
  local_30 = *(int *)(param_1 + 0x37);
  local_2c = *(undefined4 *)(param_1 + 0x3b);
  local_1e = *(undefined1 *)(param_1 + 0x1e);
  local_24 = 0x50;
  local_22 = 10;
  local_20 = 6;
  local_26 = 100;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_1b = 0;
  local_1d = 0x14;
  local_17 = 8;
  local_15 = 0x50;
  local_14 = 0x51;
  puVar1 = weapon_spawn_missile(&local_30);
  *param_2 = puVar1;
  return CONCAT31((int3)((uint)puVar1 >> 8),1);
}

/* ---- FUN_00053e90 @ 0x00053e90  size=195 ---- */
void FUN_00053e90(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int local_28;
  undefined4 local_24;
  uint local_20;
  uint local_1c;
  ushort local_18;
  undefined2 local_16;
  byte local_14;
  undefined1 local_13;
  
  uVar1 = *(undefined4 *)(param_1 + 0x3f);
  local_28 = *(int *)(param_1 + 0x37);
  local_24 = *(undefined4 *)(param_1 + 0x3b);
  local_14 = *(byte *)(param_1 + 0x25);
  local_20 = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_14 + 0x40) & 0xff) * 4) *
                   0x1800000) >> 0x10 |
             (int)((ulonglong)
                   ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_14 + 0x40) & 0xff) * 4) *
                   0x1800000) >> 0x20) << 0x10;
  local_1c = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_14 * 4) * 0x1800000) >> 0x10 |
             (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_14 * 4) * 0x1800000)
                  >> 0x20) << 0x10;
  local_18 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_16 = 4;
  local_13 = 0xe;
  puVar2 = weapon_spawn_laser(&local_28);
  *(undefined4 *)((int)puVar2 + 0x3f) = uVar1;
  melee_object_append((int)puVar2);
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined1 *)(param_1 + 0x25) = 8;
  play_sfx(0xec5,1);
  return;
}

/* ---- FUN_00053f60 @ 0x00053f60  size=596 ---- */
void FUN_00053f60(int param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  byte local_20 [4];
  char local_1c;
  
  pcVar1 = (char *)(*(int *)(param_1 + 0x3f) + 0x27);
  *pcVar1 = *pcVar1 + '\x01';
  if ((int)(400 - (uint)*(ushort *)(param_1 + 0x20)) < 7) {
    return;
  }
  if ((*(ushort *)(param_1 + 0x1c) & 0x20) == 0) {
    local_20[0] = *(byte *)(param_1 + 0x1e);
    iVar2 = *(int *)(param_1 + 0x3f);
    local_1c = '\x01';
    if (((((*(byte *)(param_1 + 0x20) & 1) == 0) && (*(int *)(param_1 + 0x43) == 0)) &&
        (iVar3 = FUN_00049660(param_1,(char *)local_20), iVar3 < 0)) ||
       ((*(char *)(iVar2 + 0x2b) != '\0' && (*(ushort *)(param_1 + 0x20) < 0x7d)))) {
      if (*(char *)(iVar2 + 0x2b) != '\0') {
        iVar3 = *(int *)(param_1 + 0x33);
        iVar6 = *(int *)(*(int *)(iVar2 + 0x12) + 0x33);
        uVar4 = coord_delta_wrap_x(*(int *)(*(int *)(iVar2 + 0x12) + 0x2f) -
                                   *(int *)(param_1 + 0x2f));
        uVar5 = coord_delta_wrap_y(iVar6 - iVar3);
        uVar4 = vec_angle_from_xy(uVar5,uVar4);
        local_20[0] = (byte)(((int)((uVar4 & 0xffff) + 8) >> 4) << 4);
        *(byte *)(param_1 + 0x1d) = *(byte *)(param_1 + 0x1d) & 0xfe;
        local_1c = '\0';
      }
    }
    else {
      *(byte *)(param_1 + 0x1d) = *(byte *)(param_1 + 0x1d) | 1;
    }
    if (*(char *)(param_1 + 0x25) != '\0') {
      *(char *)(param_1 + 0x25) = *(char *)(param_1 + 0x25) + -1;
    }
    iVar2 = *(int *)(param_1 + 0x43);
    if (iVar2 != 0) {
      iVar3 = *(int *)(iVar2 + 0x33);
      iVar6 = *(int *)(param_1 + 0x33);
      uVar4 = coord_delta_wrap_x(*(int *)(iVar2 + 0x2f) - *(int *)(param_1 + 0x2f));
      uVar5 = coord_delta_wrap_y(iVar3 - iVar6);
      iVar3 = (int)((uVar4 ^ (int)uVar4 >> 0x1f) - ((int)uVar4 >> 0x1f)) >> 0x10;
      iVar6 = (int)((uVar5 ^ (int)uVar5 >> 0x1f) - ((int)uVar5 >> 0x1f)) >> 0x10;
      if ((*(char *)(param_1 + 0x25) == '\0') && ((uint)(iVar6 * iVar6 + iVar3 * iVar3) < 0x14400))
      {
        uVar7 = vec_angle_from_xy(uVar5,uVar4);
        *(code **)(param_1 + 0x10) = FUN_00053e90;
        *(char *)(param_1 + 0x25) = (char)uVar7;
      }
      if (local_1c != '\0') {
        local_20[0] = *(byte *)(iVar2 + 0x1e);
        if ((*(byte *)(param_1 + 0x23) & 1) == 0) {
          uVar7 = (uint)((longlong)
                         *(int *)(&DAT_000c2220 + ((ushort)(local_20[0] + 0x80) & 0xff) * 4) *
                        0xf00000) >> 0x10 |
                  (int)((ulonglong)
                        ((longlong)
                         *(int *)(&DAT_000c2220 + ((ushort)(local_20[0] + 0x80) & 0xff) * 4) *
                        0xf00000) >> 0x20) << 0x10;
          uVar8 = local_20[0] + 0x40;
        }
        else {
          uVar7 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_20[0] * 4) * 0xf00000) >>
                  0x10 | (int)((ulonglong)
                               ((longlong)*(int *)(&DAT_000c2220 + (uint)local_20[0] * 4) * 0xf00000
                               ) >> 0x20) << 0x10;
          uVar8 = local_20[0] - 0x40;
        }
        uVar4 = vec_angle_from_xy(uVar5 + ((uint)((longlong)
                                                  *(int *)(&DAT_000c2220 + (uVar8 & 0xff) * 4) *
                                                 0xf00000) >> 0x10 |
                                          (int)((ulonglong)
                                                ((longlong)
                                                 *(int *)(&DAT_000c2220 + (uVar8 & 0xff) * 4) *
                                                0xf00000) >> 0x20) << 0x10),uVar4 + uVar7);
        local_20[0] = (byte)uVar4;
      }
    }
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
    *(char *)(param_1 + 0x1e) = (char)(((int)(local_20[0] + 8) >> 4) << 4);
    vec_set_polar((byte *)(param_1 + 0x26),0x400000,local_20[0]);
    return;
  }
  return;
}

/* ---- FUN_000541c0 @ 0x000541c0  size=330 ---- */
void FUN_000541c0(undefined4 *param_1,int param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  char *pcVar1;
  char cVar2;
  undefined4 *puVar3;
  byte bVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  
  if (*(byte *)(param_2 + 0x22) < 0x65) {
    if (*(int *)((int)param_1 + 0x3f) == *(int *)(param_2 + 0x3f)) {
      if ((*(ushort *)(param_2 + 0x1c) & 4) == 0) goto LAB_000542ce;
      play_sfx(0xec6,1);
      ship_add_crew(*(int *)(param_2 + 0x3f),'\x01');
    }
    else {
      *(undefined1 *)((int)param_1 + 0x25) = 0;
      projectile_impact((int)param_1,param_2,param_6,param_2,param_5,param_6);
    }
  }
  else {
    puVar3 = melee_object_new("FIGHTER CRASH");
    puVar6 = param_1;
    puVar7 = puVar3;
    for (iVar5 = 0x14; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    *(undefined1 *)puVar7 = *(undefined1 *)puVar6;
    entity_set_sprite_set((int)puVar3,0x52);
    *(ushort *)(puVar3 + 7) = *(ushort *)(puVar3 + 7) & 0xf7df;
    *(byte *)(puVar3 + 7) = *(byte *)(puVar3 + 7) | 0x20;
    *(undefined4 *)((int)puVar3 + 0x37) = *(undefined4 *)((int)puVar3 + 0x2f);
    *(undefined4 *)((int)puVar3 + 0x3b) = *(undefined4 *)((int)puVar3 + 0x33);
    cVar2 = *(char *)((int)puVar3 + 0x26);
    puVar3[5] = FUN_00054310;
    bVar4 = cVar2 - 0x40;
    if (-cVar2 == 0) {
      if ((*(byte *)((int)puVar3 + 0x23) & 1) == 0) {
LAB_00054248:
        bVar4 = cVar2 + 0x40;
      }
    }
    else if (0x80 < (byte)-cVar2) goto LAB_00054248;
    *(byte *)((int)puVar3 + 0x1e) = bVar4;
    vec_set_polar((byte *)((int)puVar3 + 0x26),0x400000,bVar4);
    melee_object_append((int)puVar3);
    vec_set_polar((byte *)((int)param_1 + 0x26),0x400000,bVar4);
  }
  *(byte *)(param_1 + 7) = *(byte *)(param_1 + 7) | 0x90;
LAB_000542ce:
  if ((*(ushort *)(param_1 + 7) & 0x10) != 0) {
    *(undefined1 *)((int)param_1 + 0x1f) = 0;
    *(byte *)(param_1 + 7) = *(byte *)(param_1 + 7) & 0xaf;
    *(undefined2 *)(param_1 + 8) = 0;
    *(byte *)(param_1 + 7) = *(byte *)(param_1 + 7) | 0x40;
    pcVar1 = (char *)(*(int *)((int)param_1 + 0x3f) + 0x27);
    *pcVar1 = *pcVar1 + -1;
  }
  return;
}

/* ---- FUN_00054310 @ 0x00054310  size=175 ---- */
void FUN_00054310(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  char *pcVar1;
  
  if (*(byte *)(param_2 + 0x22) < 0x65) {
    if (*(int *)(param_1 + 0x3f) == *(int *)(param_2 + 0x3f)) {
      if ((*(ushort *)(param_2 + 0x1c) & 4) == 0) goto LAB_00054387;
      play_sfx(0xec6,1);
      ship_add_crew(*(int *)(param_2 + 0x3f),'\x01');
    }
    else {
      *(undefined1 *)(param_1 + 0x25) = 0;
      projectile_impact(param_1,param_2,param_6,param_1,param_5,param_6);
    }
  }
  else {
    play_sfx(0xe76,1);
  }
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x90;
LAB_00054387:
  if ((*(ushort *)(param_1 + 0x1c) & 0x10) != 0) {
    *(undefined1 *)(param_1 + 0x1f) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) & 0xaf;
    *(undefined2 *)(param_1 + 0x20) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x40;
    pcVar1 = (char *)(*(int *)(param_1 + 0x3f) + 0x27);
    *pcVar1 = *pcVar1 + -1;
  }
  return;
}

/* ---- FUN_000543c0 @ 0x000543c0  size=511 ---- */
void FUN_000543c0(int param_1)

{
  char cVar1;
  int iVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  uint uVar7;
  uint uVar8;
  short sVar9;
  int iVar10;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  cVar1 = *(char *)(param_1 + 0x1e);
  uVar4 = (uint)((longlong)
                 *(int *)(&DAT_000c2220 + ((ushort)((byte)(cVar1 + 0x80U) + 0x40) & 0xff) * 4) *
                0x880000) >> 0x10 |
          (int)((ulonglong)
                ((longlong)
                 *(int *)(&DAT_000c2220 + ((ushort)((byte)(cVar1 + 0x80U) + 0x40) & 0xff) * 4) *
                0x880000) >> 0x20) << 0x10;
  uVar5 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)(byte)(cVar1 + 0x80U) * 4) * 0x880000) >>
          0x10 | (int)((ulonglong)
                       ((longlong)*(int *)(&DAT_000c2220 + (uint)(byte)(cVar1 + 0x80U) * 4) *
                       0x880000) >> 0x20) << 0x10;
  sVar9 = ('\x02' < *(char *)(iVar2 + 0x2b)) + 1;
  while (sVar9 = sVar9 + -1, sVar9 != -1) {
    puVar6 = melee_object_new("URQUAN FIGHTER");
    ship_add_crew(iVar2,-1);
    melee_object_append((int)puVar6);
    *(undefined1 *)((int)puVar6 + 0x1f) = 1;
    *(undefined1 *)((int)puVar6 + 0x22) = 0;
    *(undefined1 *)((int)puVar6 + 0x25) = 7;
    *(ushort *)(puVar6 + 7) = *(ushort *)(param_1 + 0x1c) & 3 | 0x4508;
    *(undefined2 *)(puVar6 + 8) = 400;
    entity_set_class((int)puVar6,4);
    entity_set_sprite_set((int)puVar6,0x52);
    puVar6[3] = FUN_00053f60;
    puVar6[4] = 0;
    puVar6[5] = FUN_000541c0;
    puVar6[6] = 0;
    *(undefined4 *)((int)puVar6 + 0x2f) = *(undefined4 *)(param_1 + 0x37);
    *(undefined4 *)((int)puVar6 + 0x33) = *(undefined4 *)(param_1 + 0x3b);
    *(undefined1 *)((int)puVar6 + 0x47) = 7;
    if (sVar9 == 1) {
      *(undefined1 *)((int)puVar6 + 0x23) = 1;
      *(uint *)((int)puVar6 + 0x2f) = *(int *)((int)puVar6 + 0x2f) + (uVar4 - uVar5);
      iVar10 = *(int *)((int)puVar6 + 0x33) + uVar5 + uVar4;
      bVar3 = cVar1 + 0xa0;
    }
    else {
      *(undefined1 *)((int)puVar6 + 0x23) = 2;
      *(uint *)((int)puVar6 + 0x2f) = *(int *)((int)puVar6 + 0x2f) + uVar5 + uVar4;
      iVar10 = *(int *)((int)puVar6 + 0x33) + (uVar5 - uVar4);
      bVar3 = cVar1 + 0x60;
    }
    *(int *)((int)puVar6 + 0x33) = iVar10;
    uVar7 = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(bVar3 + 0x40) & 0xff) * 4) *
                  0x400000) >> 0x10 |
            (int)((ulonglong)
                  ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(bVar3 + 0x40) & 0xff) * 4) *
                  0x400000) >> 0x20) << 0x10;
    uVar8 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)bVar3 * 4) * 0x400000) >> 0x10 |
            (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)bVar3 * 4) * 0x400000) >>
                 0x20) << 0x10;
    vec_set_xy((undefined1 *)((int)puVar6 + 0x26),uVar7,uVar8);
    *(int *)((int)puVar6 + 0x3f) = iVar2;
    *(uint *)((int)puVar6 + 0x2f) = *(int *)((int)puVar6 + 0x2f) - uVar7;
    *(uint *)((int)puVar6 + 0x33) = *(int *)((int)puVar6 + 0x33) - uVar8;
  }
  return;
}

/* ---- FUN_000545c0 @ 0x000545c0  size=139 ---- */
void FUN_000545c0(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = *(int *)((int)param_1 + 0x3f);
  piVar1 = param_2 + 4;
  *(undefined1 *)((int)param_2 + 7) = 0;
  if ((*piVar1 != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
    if (((*(ushort *)(*piVar1 + 0x1c) & 0x4000) == 0) || (*(ushort *)((int)param_2 + 0x15) < 9)) {
      if (((*(ushort *)(*piVar1 + 0x1c) & 0x400) == 0) ||
         (((3 < *(byte *)(*piVar1 + 0x22) && (*(short *)((int)param_2 + 0x15) == 2)) &&
          (0x10 < *(ushort *)((int)param_2 + 5))))) {
        *(undefined1 *)((int)param_2 + 0x17) = 0;
      }
    }
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  if (*(char *)(iVar2 + 0x1a) == '\0') {
    *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xef;
    if ((((*param_2 != 0) &&
         (iVar4 = (int)*(char *)(iVar2 + 0x2c) >> 0x1f, iVar3 = *(int *)(*param_2 + 0x3f),
         (int)(((int)*(char *)(iVar2 + 0x2c) + iVar4 * -4) - (uint)(iVar4 << 1 < 0)) >> 2 <
         (int)*(char *)(iVar2 + 0x2b))) && ((*(ushort *)(iVar3 + 0x29) & 0x10) == 0)) &&
       (((*(char *)(iVar2 + 0x27) < '\x06' ||
         ((*(ushort *)(iVar3 + 0x47) < 0x1a && ((*(ushort *)(iVar3 + 0x17) & 0x40) == 0)))) ||
        ((*(ushort *)((int)param_2 + 5) < 0xd &&
         (((*(byte *)(iVar2 + 0x16) & 3) != 0 &&
          (*(char *)(iVar2 + 0x2e) / '\x02' <= *(char *)(iVar2 + 0x2d))))))))) {
      *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 0x10;
    }
  }
  *(undefined1 *)(iVar2 + 0x27) = 0;
  return;
}

/* ---- FUN_000546f0 @ 0x000546f0  size=88 ---- */
void FUN_000546f0(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && ('\x01' < *(char *)(iVar1 + 0x2b))) &&
     (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-8);
    if (cVar2 != '\0') {
      play_sfx(0xec4,1);
      FUN_000543c0(param_1);
      *(undefined1 *)(iVar1 + 0x1a) = 9;
    }
  }
  return;
}

/* ---- FUN_00054750 @ 0x00054750  size=17 ---- */
void FUN_00054750(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x26) = 4;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x20) = 4;
  return;
}

/* ---- FUN_00054770 @ 0x00054770  size=3 ---- */
undefined1 FUN_00054770(void)

{
  return 0x2a;
}

/* ---- FUN_00054790 @ 0x00054790  size=449 ---- */
undefined4 FUN_00054790(int param_1,undefined4 *param_2,undefined4 param_3)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int unaff_ECX;
  uint uVar6;
  int unaff_ESI;
  int local_48;
  int local_44;
  ushort local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  char local_36;
  undefined2 local_35;
  undefined4 local_33;
  undefined2 local_2f;
  undefined1 local_2d;
  undefined1 local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  local_36 = *(char *)(param_1 + 0x1e);
  uVar6 = 0;
  local_3c = 0x78;
  local_3a = 1;
  local_38 = 1;
  local_2f = 1;
  local_40 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_35 = 10;
  local_33 = 0;
  local_3e = 0;
  local_2c = 0;
  local_2d = 0x54;
  local_28 = param_1;
  do {
    if (uVar6 == 0) {
      unaff_ECX = 0x140000;
      unaff_ESI = -0x800000;
    }
    else if (uVar6 < 2) {
      unaff_ECX = 0x400000;
      unaff_ESI = -0x5c0000;
    }
    else if (uVar6 == 2) {
      unaff_ECX = 0x540000;
      unaff_ESI = -0x480000;
    }
    bVar1 = local_36 + 0x40;
    uVar2 = (uint)((longlong)unaff_ECX *
                  (longlong)*(int *)(&DAT_000c2220 + ((ushort)(bVar1 + 0x40) & 0xff) * 4));
    local_24 = (uVar2 >> 0x10 |
               (int)((ulonglong)
                     ((longlong)unaff_ECX *
                     (longlong)*(int *)(&DAT_000c2220 + ((ushort)(bVar1 + 0x40) & 0xff) * 4)) >>
                    0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
    uVar2 = (uint)((longlong)unaff_ESI * (longlong)*(int *)(&DAT_000c2220 + (uint)bVar1 * 4));
    iVar3 = (uVar2 >> 0x10 |
            (int)((ulonglong)
                  ((longlong)unaff_ESI * (longlong)*(int *)(&DAT_000c2220 + (uint)bVar1 * 4)) >>
                 0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
    uVar2 = (uint)((longlong)unaff_ECX * (longlong)*(int *)(&DAT_000c2220 + (uint)bVar1 * 4));
    local_1c = (uVar2 >> 0x10 |
               (int)((ulonglong)
                     ((longlong)unaff_ECX * (longlong)*(int *)(&DAT_000c2220 + (uint)bVar1 * 4)) >>
                    0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
    uVar2 = (uint)((longlong)unaff_ESI *
                  (longlong)*(int *)(&DAT_000c2220 + ((ushort)(bVar1 + 0x40) & 0xff) * 4));
    iVar4 = (uVar2 >> 0x10 |
            (int)((ulonglong)
                  ((longlong)unaff_ESI *
                  (longlong)*(int *)(&DAT_000c2220 + ((ushort)(bVar1 + 0x40) & 0xff) * 4)) >> 0x20)
            << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
    local_48 = *(int *)(local_28 + 0x37) + (local_24 - iVar3);
    local_44 = *(int *)(local_28 + 0x3b) + local_1c + iVar4;
    local_20 = iVar3;
    puVar5 = weapon_spawn_missile(&local_48);
    *param_2 = puVar5;
    unaff_ESI = iVar4 - local_1c;
    unaff_ECX = -iVar3 - local_24;
    local_48 = *(int *)(local_28 + 0x37) + unaff_ECX;
    uVar6 = uVar6 + 1;
    local_44 = *(int *)(local_28 + 0x3b) + unaff_ESI;
    puVar5 = weapon_spawn_missile(&local_48);
    param_2[1] = puVar5;
    param_2 = param_2 + 2;
  } while ((int)uVar6 < 3);
  return CONCAT31((int3)((uint)puVar5 >> 8),6);
}

/* ---- FUN_00054960 @ 0x00054960  size=319 ---- */
void FUN_00054960(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  uint uVar6;
  
  iVar3 = *(int *)((int)param_1 + 0x3f);
  piVar1 = param_2 + 4;
  if (*(char *)(iVar3 + 0x2d) == '\0') {
    sVar4 = 0;
  }
  else {
    sVar4 = -1;
    if ((*piVar1 != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
      iVar5 = *piVar1;
      sVar4 = 0;
      if ((*(ushort *)(iVar5 + 0x1c) >> 8 & 4) == 0) {
        *(undefined1 *)((int)param_2 + 0x17) = 0;
      }
      else if ((*(char *)(iVar5 + 0x22) != '\0') || ((*(ushort *)(iVar5 + 0x1c) >> 8 & 0x40) != 0))
      {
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
  }
  if ((*(char *)(iVar3 + 0x1a) != '\0') ||
     (*(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef, sVar4 == 0)) goto LAB_00054a6e;
  if (((0 < sVar4) || (*piVar1 != 0)) && (*(ushort *)((int)param_2 + 0x15) < 3)) {
    if ((sVar4 < 1) && ((*(ushort *)((undefined4 *)*piVar1 + 7) & 4) == 0)) {
      iVar5 = FUN_000480a0((undefined4 *)*piVar1,param_1,2,0);
      if ((short)iVar5 == 0) goto LAB_00054a68;
    }
    uVar6 = melee_rand('\0');
    if ((uVar6 & 3) != 0) {
      *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xf7 | 0x10;
    }
  }
LAB_00054a68:
  *piVar1 = 0;
LAB_00054a6e:
  if (((*(char *)(iVar3 + 0x2d) != '\0') && (*param_2 != 0)) &&
     ((*(ushort *)(*(int *)(*param_2 + 0x3f) + 0x29) & 0x20) == 0)) {
    *(undefined1 *)((int)param_2 + 7) = 0;
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  return;
}

/* ---- FUN_00054ab0 @ 0x00054ab0  size=69 ---- */
void FUN_00054ab0(int param_1,int param_2)

{
  if (((1 < *(ushort *)(param_1 + 0x20)) && ((*(ushort *)(param_2 + 0x1c) >> 8 & 4) != 0)) &&
     (*(byte *)(param_2 + 0x22) != 0)) {
    *(ushort *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) + (ushort)*(byte *)(param_2 + 0x22);
  }
  ship_on_hit(param_1,param_2);
  return;
}

/* ---- FUN_00054b00 @ 0x00054b00  size=306 ---- */
void FUN_00054b00(int param_1)

{
  int iVar1;
  char cVar2;
  byte bVar3;
  
  if ((*(ushort *)(param_1 + 0x1c) & 8) != 0) {
    *(code **)(param_1 + 0x14) = FUN_00054ab0;
  }
  iVar1 = *(int *)(param_1 + 0x3f);
  if (2 < *(ushort *)(param_1 + 0x20)) {
    ship_add_energy(iVar1,*(char *)(param_1 + 0x20) + -2);
    play_sfx(0xec8,1);
  }
  if ((*(ushort *)(iVar1 + 0x17) & 0x10) == 0) {
    *(undefined1 *)(iVar1 + 0x1a) = 0;
  }
  else if ((int)*(char *)(iVar1 + 0x1a) % 6 == 0) {
    cVar2 = ship_add_energy(iVar1,-1);
    if (cVar2 == '\0') {
      *(ushort *)(iVar1 + 0x29) = *(ushort *)(iVar1 + 0x29) & 0xf7ef;
    }
    else if (*(char *)(iVar1 + 0x1a) == '\0') {
      *(undefined1 *)(iVar1 + 0x1a) = *(undefined1 *)(iVar1 + 0x27);
      play_sfx(0xec8,1);
    }
  }
  if (*(char *)(iVar1 + 0x1a) == '\0') {
    entity_set_color(param_1,0x78);
    bVar3 = 4;
    *(undefined2 *)(param_1 + 0x20) = 1;
  }
  else {
    if (*(char *)(iVar1 + 0x19) == '\0') {
      *(undefined1 *)(iVar1 + 0x19) = 1;
    }
    bVar3 = entity_get_color(param_1);
    if (bVar3 < 0x78) {
      if (bVar3 < 0x2e) {
        bVar3 = bVar3 + 1;
        if (bVar3 == 0x2b) {
          bVar3 = 0x2c;
        }
      }
      else {
        bVar3 = 0x78;
      }
    }
    else {
      bVar3 = bVar3 + 2;
      if (0x7e < bVar3) {
        bVar3 = 0x2a;
      }
    }
    entity_set_color(param_1,bVar3);
    bVar3 = 3;
    *(undefined2 *)(param_1 + 0x20) = 2;
  }
  entity_set_class(param_1,bVar3);
  return;
}

/* ---- FUN_00054c40 @ 0x00054c40  size=17 ---- */
void FUN_00054c40(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x2d) = 0xf;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x2e) = 0x1e;
  return;
}

/* ---- FUN_00054c60 @ 0x00054c60  size=3 ---- */
undefined1 FUN_00054c60(void)

{
  return 0x14;
}

/* ---- FUN_00054c80 @ 0x00054c80  size=74 ---- */
void FUN_00054c80(int param_1)

{
  char cVar1;
  int iVar2;
  byte local_10 [4];
  
  local_10[0] = *(byte *)(param_1 + 0x26);
  cVar1 = *(char *)(param_1 + 0x26);
  iVar2 = FUN_00049660(param_1,(char *)local_10);
  if (0 < (short)iVar2) {
    local_10[0] = cVar1 + (char)iVar2;
    vec_set_polar((byte *)(param_1 + 0x26),0x190000,local_10[0]);
  }
  entity_next_frame(param_1);
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  return;
}

/* ---- FUN_00054cd0 @ 0x00054cd0  size=172 ---- */
void FUN_00054cd0(int param_1,int param_2)

{
  int iVar1;
  char cVar2;
  char cVar3;
  
  if ((*(ushort *)(param_2 + 0x1c) & 4) != 0) {
    melee_queue_ship_push((uint)*(ushort *)(param_2 + 0x1c),0x89);
    play_sfx(0xecb,1);
    iVar1 = *(int *)(param_2 + 0x3f);
    cVar2 = *(char *)(iVar1 + 0x23);
    cVar3 = cVar2 + '\x01';
    *(char *)(iVar1 + 0x23) = cVar3;
    if (cVar3 == '\0') {
      *(char *)(iVar1 + 0x23) = cVar2;
    }
    cVar2 = *(char *)(iVar1 + 0x25);
    cVar3 = cVar2 + '\x01';
    *(char *)(iVar1 + 0x25) = cVar3;
    if (cVar3 == '\0') {
      *(char *)(iVar1 + 0x25) = cVar2;
    }
    if (*(byte *)(iVar1 + 0x1e) < 5) {
      cVar2 = *(char *)(iVar1 + 0x1e) * '\x02';
    }
    else {
      cVar3 = *(char *)(iVar1 + 0x1e) + -1;
      cVar2 = cVar3 * (*(byte *)(iVar1 + 0x1d) / *(byte *)(iVar1 + 0x1e));
      *(char *)(iVar1 + 0x1e) = cVar3;
    }
    *(char *)(iVar1 + 0x1d) = cVar2;
    *(undefined2 *)(iVar1 + 0x47) = 0;
  }
  *(undefined1 *)(param_1 + 0x1f) = 0;
  *(undefined2 *)(param_1 + 0x20) = 0;
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x90;
  return;
}
