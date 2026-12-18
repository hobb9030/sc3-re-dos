/* ==================================================================
 * src_reconstructed/game/misc/batch_04b720_04c8e0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0004b720@0004b720, FUN_0004b870@0004b870, FUN_0004b8c0@0004b8c0, FUN_0004b8e0@0004b8e0, FUN_0004b900@0004b900, FUN_0004b9c0@0004b9c0, FUN_0004bc00@0004bc00, FUN_0004bc60@0004bc60, FUN_0004bcb0@0004bcb0, FUN_0004bcc0@0004bcc0, FUN_0004bcf0@0004bcf0, FUN_0004bd00@0004bd00, FUN_0004bd20@0004bd20, FUN_0004bd60@0004bd60, FUN_0004be30@0004be30, FUN_0004c050@0004c050, FUN_0004c290@0004c290, FUN_0004c310@0004c310, FUN_0004c420@0004c420, FUN_0004c5f0@0004c5f0, FUN_0004c720@0004c720, FUN_0004c770@0004c770, FUN_0004c790@0004c790, FUN_0004c7b0@0004c7b0, FUN_0004c8e0@0004c8e0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0004b720 @ 0x0004b720  size=334 ---- */
void FUN_0004b720(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int local_28;
  int local_24;
  int local_20;
  byte local_1c;
  
  local_20 = *(int *)(param_1 + 0x3f);
  iVar2 = *(int *)(local_20 + 0x12);
  if ((*(ushort *)(local_20 + 0x17) & 0x10) == 0) {
    local_1c = *(char *)(param_1 + 0x1e) - *(char *)(iVar2 + 0x26);
    vec_get(iVar2 + 0x26,&local_24,&local_28);
    uVar1 = *(undefined1 *)(param_1 + 0x1e);
    *(undefined1 *)(iVar2 + 0x1e) = uVar1;
    *(undefined1 *)(iVar2 + 0x26) = uVar1;
    *(undefined4 *)(iVar2 + 0x37) = *(undefined4 *)(param_1 + 0x37);
    *(undefined4 *)(iVar2 + 0x3b) = *(undefined4 *)(param_1 + 0x3b);
    uVar3 = (uint)((longlong)local_24 *
                  (longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1c + 0x40) & 0xff) * 4));
    uVar4 = (uint)((longlong)local_28 * (longlong)*(int *)(&DAT_000c2220 + (uint)local_1c * 4));
    *(uint *)(iVar2 + 0x27) =
         ((uVar3 >> 0x10 |
          (int)((ulonglong)
                ((longlong)local_24 *
                (longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1c + 0x40) & 0xff) * 4)) >> 0x20)
          << 0x10) + (uint)((uVar3 >> 0xf & 1) != 0)) -
         ((uVar4 >> 0x10 |
          (int)((ulonglong)
                ((longlong)local_28 * (longlong)*(int *)(&DAT_000c2220 + (uint)local_1c * 4)) >>
               0x20) << 0x10) + (uint)((uVar4 >> 0xf & 1) != 0));
    uVar3 = (uint)((longlong)local_24 * (longlong)*(int *)(&DAT_000c2220 + (uint)local_1c * 4));
    uVar4 = (uint)((longlong)local_28 *
                  (longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1c + 0x40) & 0xff) * 4));
    *(uint *)(iVar2 + 0x2b) =
         (uVar3 >> 0x10 |
         (int)((ulonglong)
               ((longlong)local_24 * (longlong)*(int *)(&DAT_000c2220 + (uint)local_1c * 4)) >> 0x20
              ) << 0x10) + (uint)((uVar3 >> 0xf & 1) != 0) +
         (uVar4 >> 0x10 |
         (int)((ulonglong)
               ((longlong)local_28 *
               (longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1c + 0x40) & 0xff) * 4)) >> 0x20)
         << 0x10) + (uint)((uVar4 >> 0xf & 1) != 0);
    *(undefined2 *)(param_1 + 0x20) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
    play_sfx(*(ushort *)(local_20 + 0x56),1);
    return;
  }
  *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + '\x01';
  if (0x32 < *(byte *)(param_1 + 0x23)) {
    *(undefined1 *)(param_1 + 0x23) = 0;
    play_sfx(0xe81,1);
  }
  *(short *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) + 1;
  *(char *)(local_20 + 0x1a) = *(char *)(local_20 + 0x1a) + '\x01';
  return;
}

/* ---- FUN_0004b870 @ 0x0004b870  size=80 ---- */
void FUN_0004b870(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-4);
    if (cVar2 != '\0') {
      play_sfx(*(ushort *)(iVar1 + 0x54),1);
      FUN_0004b420(param_1);
      *(undefined1 *)(iVar1 + 0x1a) = *(undefined1 *)(iVar1 + 0x27);
    }
  }
  return;
}

/* ---- FUN_0004b8c0 @ 0x0004b8c0  size=17 ---- */
void FUN_0004b8c0(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x20) = 3;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x26) = 5;
  return;
}

/* ---- FUN_0004b8e0 @ 0x0004b8e0  size=3 ---- */
undefined1 FUN_0004b8e0(void)

{
  return 0x28;
}

/* ---- FUN_0004b900 @ 0x0004b900  size=183 ---- */
undefined4 FUN_0004b900(int param_1,int *param_2)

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
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_26 = 0x5a;
  local_24 = 0x50;
  local_22 = 1;
  local_20 = 2;
  local_1d = 0xf;
  local_1b = (code *)((*(ushort *)(param_1 + 0x1c) & 0xff) & 0xffffff04);
  if ((*(ushort *)(param_1 + 0x1c) & 4) != 0) {
    local_1b = FUN_0004bc00;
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

/* ---- FUN_0004b9c0 @ 0x0004b9c0  size=568 ---- */
void FUN_0004b9c0(int param_1)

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
    for (uVar9 = 1; iVar3 = local_40, uVar9 < 9; uVar9 = uVar9 + 1) {
      uVar6 = coord_delta_wrap_x(iVar4 - local_2c);
      local_28 = uVar6;
      local_3c = coord_delta_wrap_y(iVar5 - iVar3);
      local_38 = (int)((uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f)) >> 0x10;
      iVar3 = (int)((local_3c ^ (int)local_3c >> 0x1f) - ((int)local_3c >> 0x1f)) >> 0x10;
      if ((uint)(iVar3 * iVar3 + local_38 * local_38) <= (uint)uVar9 * (uint)uVar9 * 0x6400) break;
      iVar4 = coord_wrap_x(local_30 + iVar4);
      iVar5 = coord_wrap_y(local_34 + iVar5);
    }
    if (uVar9 < 9) {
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
      local_51 = 8;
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

/* ---- FUN_0004bc00 @ 0x0004bc00  size=87 ---- */
void FUN_0004bc00(int param_1)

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
  vec_set_polar((byte *)(param_1 + 0x26),0xa00000,local_c[0]);
  return;
}

/* ---- FUN_0004bc60 @ 0x0004bc60  size=70 ---- */
undefined4 FUN_0004bc60(undefined4 *param_1,int *param_2,int param_3)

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

/* ---- FUN_0004bcb0 @ 0x0004bcb0  size=1 ---- */
void FUN_0004bcb0(void)

{
  return;
}

/* ---- FUN_0004bcc0 @ 0x0004bcc0  size=36 ---- */
void FUN_0004bcc0(int param_1)

{
  if (((*(ushort *)(*(int *)(param_1 + 0x3f) + 0x17) & 0x10) != 0) &&
     (*(char *)(*(int *)(param_1 + 0x3f) + 0x1a) == '\0')) {
    FUN_0004b9c0(param_1);
  }
  return;
}

/* ---- FUN_0004bcf0 @ 0x0004bcf0  size=8 ---- */
void FUN_0004bcf0(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x22) = 3;
  return;
}

/* ---- FUN_0004bd00 @ 0x0004bd00  size=3 ---- */
undefined1 FUN_0004bd00(void)

{
  return 0x28;
}

/* ---- FUN_0004bd20 @ 0x0004bd20  size=61 ---- */
uint FUN_0004bd20(uint param_1,undefined4 *param_2)

{
  uint uVar1;
  
  uVar1 = entity_get_sprite_set_idx(param_1);
  if ((char)uVar1 == '\x1d') {
    uVar1 = 0x1e;
    *(code **)(param_1 + 0x14) = FUN_0004c5f0;
  }
  else {
    uVar1 = 0x1d;
    *(code **)(param_1 + 0x14) = ship_on_hit;
  }
  uVar1 = entity_set_sprite_set(param_1,uVar1);
  *param_2 = 0;
  return uVar1 & 0xffffff00;
}

/* ---- FUN_0004bd60 @ 0x0004bd60  size=193 ---- */
void FUN_0004bd60(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int local_3c;
  undefined4 local_38;
  ushort local_34;
  undefined2 local_32;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  char local_2a;
  undefined2 local_29;
  code *local_27;
  undefined2 local_23;
  undefined1 local_21;
  undefined1 local_20;
  int local_1c;
  int local_18;
  
  uVar1 = *(undefined4 *)(param_1 + 0x3f);
  local_3c = *(int *)(param_1 + 0x37);
  local_38 = *(undefined4 *)(param_1 + 0x3b);
  local_2a = *(char *)(param_1 + 0x1e) + -0x80;
  local_32 = 100;
  local_30 = 0x3c;
  local_2e = 4;
  local_34 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_29 = 0x40;
  local_23 = 0;
  local_27 = FUN_0004c420;
  local_2c = 1;
  local_21 = 0x1f;
  local_20 = 0;
  puVar2 = weapon_spawn_missile(&local_3c);
  if (puVar2 != (undefined4 *)0x0) {
    *(undefined4 *)((int)puVar2 + 0x3f) = uVar1;
    vec_get(param_1 + 0x26,&local_1c,&local_18);
    vec_add((undefined1 *)((int)puVar2 + 0x26),local_1c,local_18);
    melee_object_append((int)puVar2);
  }
  return;
}

/* ---- FUN_0004be30 @ 0x0004be30  size=542 ---- */
void FUN_0004be30(int param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  uint unaff_ECX;
  int local_5c;
  undefined4 local_58;
  ushort local_54;
  undefined2 local_52;
  undefined2 local_50;
  undefined2 local_4e;
  undefined2 local_4c;
  undefined1 local_4a;
  undefined2 local_49;
  undefined4 local_47;
  undefined2 local_43;
  undefined1 local_41;
  undefined1 local_40;
  int local_3c;
  int local_38;
  uint local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  uint local_18;
  
  iVar5 = *(int *)(param_1 + 0x3f);
  local_5c = *(int *)(param_1 + 0x37);
  local_58 = *(undefined4 *)(param_1 + 0x3b);
  local_52 = 0;
  local_50 = 0x50;
  local_4e = 1;
  local_43 = 1;
  local_54 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_40 = 0;
  local_49 = 10;
  local_4c = 2;
  local_47 = 0;
  local_41 = 0x20;
  local_3c = iVar5;
  local_38 = param_1;
  if ((param_2 == 0) && ((iVar5 == 0 || (*(int *)(iVar5 + 0x12) == 0)))) {
    uVar1 = melee_rand('\0');
    local_4a = (undefined1)uVar1;
  }
  else {
    if (param_2 == 0) {
      local_34 = coord_delta_wrap_x(*(int *)(param_1 + 0x37) -
                                    *(int *)(*(int *)(iVar5 + 0x12) + 0x37));
      unaff_ECX = coord_delta_wrap_y(*(int *)(local_38 + 0x3b) -
                                     *(int *)(*(int *)(iVar5 + 0x12) + 0x3b));
    }
    else {
      local_24 = *(int *)(param_1 + 0x37);
      local_28 = *(int *)(param_1 + 0x3b);
      local_2c = *(int *)(param_2 + 0x37);
      local_30 = *(int *)(param_2 + 0x3b);
      local_18 = 1;
      vec_get(param_2 + 0x26,&local_1c,&local_20);
      for (; uVar1 = local_18 & 0xffff, uVar1 < 0xb; local_18 = local_18 + 1) {
        iVar2 = coord_wrap_x(local_2c + local_1c);
        iVar5 = local_28;
        local_2c = iVar2;
        iVar3 = coord_wrap_y(local_30 + local_20);
        local_30 = iVar3;
        melee_draw_world_line(local_24,iVar5,iVar2,iVar3,0xe);
        iVar5 = local_28;
        uVar4 = coord_delta_wrap_x(iVar2 - local_24);
        local_34 = uVar4;
        unaff_ECX = coord_delta_wrap_y(iVar3 - iVar5);
        iVar2 = (int)((uVar4 ^ (int)uVar4 >> 0x1f) - ((int)uVar4 >> 0x1f)) >> 0x10;
        iVar5 = (int)((unaff_ECX ^ (int)unaff_ECX >> 0x1f) - ((int)unaff_ECX >> 0x1f)) >> 0x10;
        if ((uint)(iVar2 * iVar2 + iVar5 * iVar5) <= uVar1 * uVar1 * 0x6400) break;
      }
    }
    uVar1 = vec_angle_from_xy(unaff_ECX,local_34);
    local_4a = (undefined1)uVar1;
  }
  *(undefined2 *)(local_38 + 0x20) = 0;
  *(byte *)(local_38 + 0x1c) = *(byte *)(local_38 + 0x1c) | 0x10;
  puVar6 = weapon_spawn_missile(&local_5c);
  if (puVar6 != (undefined4 *)0x0) {
    *(int *)((int)puVar6 + 0x3f) = local_3c;
    melee_object_append((int)puVar6);
  }
  play_sfx(*(ushort *)(local_3c + 0x56),1);
  return;
}

/* ---- FUN_0004c050 @ 0x0004c050  size=212 ---- */
void FUN_0004c050(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iStack_1c;
  
  iVar3 = *(int *)((int)param_1 + 0x3f);
  piVar1 = param_2 + 4;
  iVar7 = -1;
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
  if ((*param_2 != 0) && (iVar4 = *(int *)(*param_2 + 0x3f), iVar4 != 0)) {
    if ((*(ushort *)(iVar4 + 0x29) & 0x20) == 0) {
      if ((*(ushort *)(iVar4 + 0x29) >> 8 & 0x20) == 0) {
        *(undefined1 *)((int)param_2 + 7) = 0;
      }
      else {
        *(undefined1 *)((int)param_2 + 7) = 2;
      }
    }
    else {
      *(undefined1 *)((int)param_2 + 7) = 1;
    }
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef;
  iVar4 = 0;
  if (*param_2 != 0) {
    iVar4 = *(int *)(*param_2 + 0x3f);
  }
  if ((((*(char *)(iVar3 + 0x1a) == '\0') && (*param_2 != 0)) &&
      (*(ushort *)((int)param_2 + 5) < 0x32)) ||
     ((iVar4 != 0 && ((*(ushort *)(iVar4 + 0x29) >> 8 & 0x20) != 0)))) {
    uVar5 = coord_delta_wrap_x(*(int *)((int)param_1 + 0x37) - *(int *)(*param_2 + 0x37));
    iVar7 = (int)((uVar5 ^ (int)uVar5 >> 0x1f) - ((int)uVar5 >> 0x1f)) >> 0x10;
    uVar6 = coord_delta_wrap_y(*(int *)((int)param_1 + 0x3b) - *(int *)(*param_2 + 0x3b));
    iStack_1c = (int)((uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f)) >> 0x10;
    uVar5 = vec_angle_from_xy(uVar6,uVar5);
    if (((*(ushort *)((int)param_2 + 5) < 0xf) ||
        ((int)(((uVar5 & 0xff) - (uint)*(byte *)(*param_2 + 0x26)) + 0x20) < 0x40)) &&
       ((int)(((uVar5 & 0xff) - (uint)*(byte *)((int)param_1 + 0x1e)) + 0x20) < 0x40)) {
      *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) | 0x10;
    }
  }
  if ((*(char *)(iVar3 + 0x19) == '\0') && (*param_2 != 0)) {
    if (iVar7 == -1) {
      uVar5 = coord_delta_wrap_x(*(int *)((int)param_1 + 0x37) - *(int *)(*param_2 + 0x37));
      uVar6 = coord_delta_wrap_y(*(int *)((int)param_1 + 0x3b) - *(int *)(*param_2 + 0x3b));
      iStack_1c = (int)((uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f)) >> 0x10;
      iVar7 = (int)((uVar5 ^ (int)uVar5 >> 0x1f) - ((int)uVar5 >> 0x1f)) >> 0x10;
    }
    if ((((iVar7 < 0x65) && (iStack_1c < 0x65)) && (iStack_1c * iStack_1c + iVar7 * iVar7 < 0x2711))
       && (((*(ushort *)(iVar4 + 0x29) >> 8 & 0x20) == 0 &&
           (*(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) | 8, *(char *)(iVar3 + 0x1b) < '\b')))
       ) {
      *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef;
    }
  }
  return;
}

/* ---- FUN_0004c290 @ 0x0004c290  size=114 ---- */
void FUN_0004c290(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  *(undefined1 *)(iVar1 + 0x27) = 0;
  if (*(char *)(iVar1 + 0x19) == '\x01') {
    uVar2 = entity_get_sprite_set_idx(param_1);
    if ((char)uVar2 == '\x1e') {
      *(code **)(param_1 + 0x14) = ship_on_hit;
      entity_set_sprite_set(param_1,0x1d);
      play_sfx(*(ushort *)(iVar1 + 0x50),1);
    }
  }
  if (((*(char *)(iVar1 + 0x19) == '\0') && ((*(byte *)(iVar1 + 0x16) & 8) != 0)) &&
     ('\x04' < *(char *)(iVar1 + 0x2d))) {
    play_sfx(*(ushort *)(iVar1 + 0x50),1);
  }
  return;
}

/* ---- FUN_0004c310 @ 0x0004c310  size=261 ---- */
void FUN_0004c310(int param_1)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = *(int *)(param_1 + 0x43);
  iVar3 = *(int *)(param_1 + 0x3f);
  if (iVar2 == 0) {
    *(undefined2 *)(param_1 + 0x20) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
    if (iVar3 == 0) {
      return;
    }
    iVar5 = *(int *)(iVar3 + 0x12);
    if (iVar5 == 0) {
      return;
    }
    *(code **)(iVar5 + 0x14) = ship_on_hit;
    goto LAB_0004c40a;
  }
  uVar1 = *(ushort *)(param_1 + 0x20);
  if (uVar1 < 0xb) {
    if (uVar1 < 7) {
      if (uVar1 == 5) goto LAB_0004c35f;
    }
    else if ((uVar1 < 8) || (uVar1 == 9)) {
LAB_0004c35f:
      entity_take_damage(iVar2,'\x01');
    }
  }
  else {
    if (uVar1 < 0xc) goto LAB_0004c35f;
    if (uVar1 < 0xf) {
      if (uVar1 == 0xd) goto LAB_0004c35f;
    }
    else {
      if (uVar1 < 0x10) goto LAB_0004c35f;
      if ((uVar1 == 0x14) && (iVar3 != 0)) {
        play_sfx(*(ushort *)(iVar3 + 0x52),1);
      }
    }
  }
  if (iVar3 == 0) {
    return;
  }
  iVar5 = *(int *)(iVar3 + 0x12);
  if (iVar5 == 0) {
    return;
  }
  if (*(char *)(iVar3 + 0x2b) < '\x01') {
    return;
  }
  iVar4 = coord_wrap_x(*(int *)(iVar2 + 0x37) + *(int *)(param_1 + 0x27));
  *(int *)(iVar5 + 0x37) = iVar4;
  iVar4 = coord_wrap_y(*(int *)(iVar2 + 0x3b) + *(int *)(param_1 + 0x2b));
  *(int *)(iVar5 + 0x3b) = iVar4;
  *(char *)(iVar5 + 0x1e) = *(char *)(iVar2 + 0x1e) + *(char *)(param_1 + 0x1e);
  *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xf8;
  if (*(short *)(param_1 + 0x20) != 1) {
    return;
  }
  *(code **)(iVar5 + 0x14) = ship_on_hit;
LAB_0004c40a:
  entity_set_sprite_set(iVar5,0x1d);
  return;
}

/* ---- FUN_0004c420 @ 0x0004c420  size=456 ---- */
void FUN_0004c420(int param_1)

{
  bool bVar1;
  uint uVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint local_20;
  uint local_1c;
  
  iVar4 = *(int *)(param_1 + 0x3f);
  if ((*(char *)(iVar4 + 0x2b) == '\0') ||
     (cVar3 = *(char *)(iVar4 + 0x27) + '\x01', *(char *)(iVar4 + 0x27) = cVar3, cVar3 < '\a')) {
    *(short *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) + 1;
    if (*(char *)(param_1 + 0x23) == '\0') {
      entity_next_frame(param_1);
      *(undefined1 *)(param_1 + 0x23) = 1;
    }
    else {
      *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
    }
    vec_get(param_1 + 0x26,&local_1c,&local_20);
    if ((local_1c != 0) || (local_20 != 0)) {
      local_1c = local_1c - ((int)local_1c >> 3);
      local_20 = local_20 - ((int)local_20 >> 3);
      if (((int)((local_1c ^ (int)local_1c >> 0x1f) - ((int)local_1c >> 0x1f)) < 0x10000) &&
         ((int)((local_20 ^ (int)local_20 >> 0x1f) - ((int)local_20 >> 0x1f)) < 0x10000)) {
        local_1c = 0;
        local_20 = 0;
      }
      vec_set_xy((undefined1 *)(param_1 + 0x26),local_1c,local_20);
    }
    iVar4 = melee_get_other_ship(*(int *)(iVar4 + 0x12));
    if (iVar4 != 0) {
      cVar3 = entity_get_class(iVar4);
      if ((cVar3 == '\x03') && (cVar3 = entity_get_color(iVar4), cVar3 == '\0')) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
      if (bVar1) {
        local_1c = coord_delta_wrap_x(*(int *)(iVar4 + 0x37) - *(int *)(param_1 + 0x37));
        local_20 = coord_delta_wrap_y(*(int *)(iVar4 + 0x3b) - *(int *)(param_1 + 0x3b));
        uVar6 = (int)((local_1c ^ (int)local_1c >> 0x1f) - ((int)local_1c >> 0x1f)) >> 0x10;
        uVar2 = (int)((local_20 ^ (int)local_20 >> 0x1f) - ((int)local_20 >> 0x1f)) >> 0x10;
        if (((uVar6 < 0x3e9) && (uVar2 < 0x3e9)) && (uVar2 * uVar2 + uVar6 * uVar6 < 0xf4241)) {
          FUN_0004be30(param_1,iVar4,iVar4);
        }
      }
    }
  }
  else {
    iVar5 = 0;
    iVar4 = *(int *)(param_1 + 4);
    while (iVar4 != 0) {
      if (((*(ushort *)(iVar4 + 0x1c) & 4) == 0) &&
         ((*(ushort *)(param_1 + 0x1c) & 3) == (*(ushort *)(iVar4 + 0x1c) & 3))) {
        iVar5 = iVar4;
      }
      if (iVar4 == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *(int *)(iVar4 + 4);
      }
    }
    if (iVar5 != 0) {
      *(undefined2 *)(iVar5 + 0x20) = 0;
      *(byte *)(iVar5 + 0x1c) = *(byte *)(iVar5 + 0x1c) | 0x10;
      return;
    }
  }
  return;
}

/* ---- FUN_0004c5f0 @ 0x0004c5f0  size=292 ---- */
void FUN_0004c5f0(int param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5,
                 int param_6)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  
  if ((*(ushort *)(param_2 + 0x1c) & 4) == 0) {
    ship_on_hit(param_1,param_2);
    return;
  }
  uVar2 = coord_delta_wrap_x(param_5 - *(int *)(param_1 + 0x2f));
  uVar3 = coord_delta_wrap_y(param_6 - *(int *)(param_1 + 0x33));
  uVar2 = vec_angle_from_xy(uVar3,uVar2);
  if ((int)(((uVar2 & 0xff) - (uint)*(byte *)(param_1 + 0x1e)) + 0x20) < 0x40) {
    iVar4 = coord_delta_wrap_x(*(int *)(param_1 + 0x2f) - *(int *)(param_2 + 0x2f));
    iVar5 = coord_delta_wrap_x(*(int *)(param_1 + 0x33) - *(int *)(param_2 + 0x33));
    *(char *)(param_1 + 0x1e) = (char)uVar2;
    puVar6 = melee_object_new("Dak Grabber");
    puVar6[3] = FUN_0004c310;
    *(ushort *)(puVar6 + 7) = *(ushort *)(param_1 + 0x1c) & 3 | 0x2440;
    cVar1 = *(char *)(param_2 + 0x1e);
    *(undefined2 *)(puVar6 + 8) = 0x14;
    *(char *)((int)puVar6 + 0x1e) = (char)uVar2 - cVar1;
    *(int *)((int)puVar6 + 0x27) = iVar4 - (iVar4 >> 2);
    *(int *)((int)puVar6 + 0x2b) = iVar5 - (iVar5 >> 2);
    *(undefined4 *)((int)puVar6 + 0x3f) = *(undefined4 *)(param_1 + 0x3f);
    *(int *)((int)puVar6 + 0x43) = param_2;
    entity_set_class((int)puVar6,0);
    melee_object_insert_before((int)puVar6,param_1);
    *(code **)(param_1 + 0x14) = ship_on_hit;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x80;
    return;
  }
  ship_on_hit(param_1,param_2);
  return;
}

/* ---- FUN_0004c720 @ 0x0004c720  size=76 ---- */
void FUN_0004c720(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-3);
    if (cVar2 != '\0') {
      FUN_0004bd60(param_1);
      *(undefined1 *)(iVar1 + 0x1a) = 10;
      play_sfx(*(ushort *)(iVar1 + 0x54),1);
    }
  }
  return;
}

/* ---- FUN_0004c770 @ 0x0004c770  size=17 ---- */
void FUN_0004c770(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1e) = 6;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x24) = 0xc;
  return;
}

/* ---- FUN_0004c790 @ 0x0004c790  size=3 ---- */
undefined1 FUN_0004c790(void)

{
  return 0x14;
}

/* ---- FUN_0004c7b0 @ 0x0004c7b0  size=290 ---- */
undefined4 FUN_0004c7b0(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 auStack_8c [7];
  byte local_6e;
  undefined2 local_6c;
  uint local_65;
  uint local_61;
  int local_38;
  undefined4 local_34;
  ushort local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  char local_26;
  undefined2 local_25;
  undefined4 local_23;
  undefined2 local_1f;
  undefined1 local_1d;
  undefined1 local_1c;
  byte local_18 [4];
  
  local_38 = *(int *)((int)param_1 + 0x37);
  local_34 = *(undefined4 *)((int)param_1 + 0x3b);
  local_26 = *(char *)((int)param_1 + 0x1e);
  local_2e = 0x2a;
  local_2c = 0x50;
  local_2a = 1;
  local_30 = *(ushort *)(param_1 + 7) & 3 | 0x100;
  local_28 = 1;
  if (*(char *)(*(int *)((int)param_1 + 0x3f) + 0x1c) == '\0') {
    local_25 = 10;
  }
  else {
    local_25 = 0xf;
  }
  local_23 = 0;
  local_1c = 0;
  local_1f = 1;
  local_1d = 0x23;
  puVar1 = auStack_8c;
  for (iVar2 = 0x14; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = *param_1;
    param_1 = param_1 + 1;
    puVar1 = puVar1 + 1;
  }
  *(undefined1 *)puVar1 = *(undefined1 *)param_1;
  local_6c = 10;
  local_18[0] = local_6e;
  local_65 = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_6e + 0x40) & 0xff) * 4) *
                   0xa00000) >> 0x10 |
             (int)((ulonglong)
                   ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_6e + 0x40) & 0xff) * 4) *
                   0xa00000) >> 0x20) << 0x10;
  local_61 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_6e * 4) * 0xa00000) >> 0x10 |
             (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_6e * 4) * 0xa00000) >>
                  0x20) << 0x10;
  iVar2 = FUN_000497f0((int)auStack_8c,(char *)local_18,(uint)local_6e);
  if (0 < iVar2) {
    local_26 = local_26 + (char)iVar2;
  }
  puVar1 = weapon_spawn_missile(&local_38);
  *param_2 = puVar1;
  return CONCAT31((int3)((uint)puVar1 >> 8),1);
}

/* ---- FUN_0004c8e0 @ 0x0004c8e0  size=196 ---- */
void FUN_0004c8e0(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  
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
  if (((*param_2 != 0) && (iVar4 = *(int *)(*param_2 + 0x3f), iVar4 != 0)) &&
     ((*(ushort *)(iVar4 + 0x29) & 0x20) == 0)) {
    if ((*(ushort *)(iVar4 + 0x29) >> 8 & 0x20) == 0) {
      *(undefined1 *)((int)param_2 + 7) = 0;
    }
    else {
      *(undefined1 *)((int)param_2 + 7) = 2;
    }
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  if (*(char *)(iVar3 + 0x1a) == '\0') {
    *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef;
    if ((((*(char *)(iVar3 + 0x2b) < *(char *)(iVar3 + 0x2c)) && ('\x01' < *(char *)(iVar3 + 0x2d)))
        && ((*param_2 == 0 || (0x18 < *(ushort *)((int)param_2 + 5))))) &&
       ((*(byte *)(iVar3 + 0x16) & 8) == 0)) {
      *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) | 0x10;
    }
    else {
      *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef;
    }
  }
  return;
}
