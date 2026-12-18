/* ==================================================================
 * src_reconstructed/game/misc/batch_02b5d0_049f30.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0002b5d0@0002b5d0, FUN_0002bdf0@0002bdf0, FUN_0002d6d0@0002d6d0, FUN_0002ea30@0002ea30, FUN_00041a10@00041a10, FUN_00041a60@00041a60, FUN_00041c00@00041c00, FUN_00041c20@00041c20, FUN_00041cc0@00041cc0, FUN_00041e20@00041e20, FUN_00041ff0@00041ff0, FUN_00043100@00043100, FUN_00044bb0@00044bb0, FUN_000480a0@000480a0, FUN_00048230@00048230, FUN_00048290@00048290, FUN_00048320@00048320, FUN_00048610@00048610, FUN_00048aa0@00048aa0, FUN_00048ad0@00048ad0, FUN_00048c00@00048c00, FUN_00048d40@00048d40, FUN_00049660@00049660, FUN_000497f0@000497f0, FUN_00049f30@00049f30
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0002b5d0 @ 0x0002b5d0  size=6 ---- */
undefined4 FUN_0002b5d0(void)

{
  return DAT_000c0b48;
}

/* ---- FUN_0002bdf0 @ 0x0002bdf0  size=74 ---- */
void FUN_0002bdf0(void *param_1)

{
  void *pvVar1;
  
  if (DAT_000b4852 == *(short *)((int)param_1 + 2)) {
    ui_post_event(0x4000);
  }
  for (pvVar1 = *(void **)((int)param_1 + 0x2c); pvVar1 != (void *)0x0;
      pvVar1 = (void *)ship_free(pvVar1)) {
  }
  memset(param_1,0,0x30);
  *(undefined4 *)((int)param_1 + 6) = 0xffffffff;
  return;
}

/* ---- FUN_0002d6d0 @ 0x0002d6d0  size=6 ---- */
void FUN_0002d6d0(undefined4 param_1)

{
  DAT_000c109c = param_1;
  return;
}

/* ---- FUN_0002ea30 @ 0x0002ea30  size=107 ---- */
void FUN_0002ea30(char param_1)

{
  int iVar1;
  
  if (DAT_000c2876 != 0) {
    net_link_abort('\0',param_1);
  }
  DAT_000c120a = 0;
  while( true ) {
    iVar1 = melee_object_first();
    if (iVar1 == 0) break;
    melee_object_free(iVar1);
  }
  sprite_sets_free_all();
  melee_starfield_free();
  if ((DAT_000c2876 != 0) && (DAT_000c28bc != 0)) {
    melee_swap_player_state();
  }
  DAT_000c1286 = 0xffff;
  DAT_000c1284 = 0xffff;
  return;
}

/* ---- FUN_00041a10 @ 0x00041a10  size=72 ---- */
uint FUN_00041a10(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  out(0x43,0);
  uVar1 = in(0x40);
  uVar2 = in(0x40);
  return ((uint)CONCAT11(uVar2,uVar1) * 1000) / 0xb6;
}

/* ---- FUN_00041a60 @ 0x00041a60  size=412 ---- */
uint FUN_00041a60(byte param_1,ushort *param_2,ushort *param_3)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  ushort uVar7;
  int iVar8;
  
  uVar4 = thunk_FUN_0007dfcc();
  uVar5 = FUN_00041a10();
  uVar7 = (ushort)uVar5;
  iVar8 = 0;
  out(0x201,0);
  uVar6 = uVar5;
  do {
    bVar1 = in(0x201);
    if (param_1 == 0) {
      if (((ushort)uVar5 == uVar7) && ((bVar1 & 1) == 0)) {
        uVar5 = FUN_00041a10();
      }
      if ((ushort)uVar6 == uVar7) {
        bVar2 = bVar1 & 2;
        goto joined_r0x00041af8;
      }
    }
    else {
      if (((ushort)uVar5 == uVar7) && ((bVar1 & 4) == 0)) {
        uVar5 = FUN_00041a10();
      }
      if ((ushort)uVar6 == uVar7) {
        bVar2 = bVar1 & 8;
joined_r0x00041af8:
        if (bVar2 == 0) {
          uVar6 = FUN_00041a10();
        }
      }
    }
    if (((bVar1 & 0xf) == 0) || (iVar8 = iVar8 + 1, 9999 < iVar8)) {
      FUN_00070ff5(uVar4);
      uVar3 = uVar7;
      if (uVar7 < (ushort)uVar5) {
        uVar3 = uVar7 - 1;
      }
      if (uVar7 < (ushort)uVar6) {
        uVar7 = uVar7 - 1;
      }
      *param_2 = (ushort)((int)(uint)(ushort)(uVar3 - (ushort)uVar5) >> 6);
      *param_3 = (ushort)((int)(uint)(ushort)(uVar7 - (ushort)uVar6) >> 6);
      if ((*param_2 == 0) || (400 < *param_2)) {
        *param_2 = *(ushort *)(&DAT_000c286c + (uint)param_1 * 2);
      }
      if ((*param_3 == 0) || (400 < *param_3)) {
        *param_3 = *(ushort *)(&DAT_000c2870 + (uint)param_1 * 2);
      }
      *(ushort *)(&DAT_000c286c + (uint)param_1 * 2) = *param_2;
      *(ushort *)(&DAT_000c2870 + (uint)param_1 * 2) = *param_3;
      bVar1 = in(0x201);
      return ~(uint)bVar1;
    }
  } while( true );
}

/* ---- FUN_00041c00 @ 0x00041c00  size=19 ---- */
byte FUN_00041c00(byte param_1)

{
  byte bVar1;
  
  bVar1 = in(0x201);
  return ~bVar1 & param_1;
}

/* ---- FUN_00041c20 @ 0x00041c20  size=147 ---- */
uint FUN_00041c20(void)

{
  uint uVar1;
  uint uVar2;
  ushort local_1c [2];
  ushort local_18 [2];
  
  uVar1 = FUN_00041a60(0,local_18,local_1c);
  uVar2 = 0;
  if ((uint)local_18[0] < (uint)DAT_000c2860 + (uint)DAT_000c2858) {
    uVar2 = 1;
  }
  else if ((int)((uint)DAT_000c285c - (uint)DAT_000c2858) < (int)(uint)local_18[0]) {
    uVar2 = 2;
  }
  if ((uint)local_1c[0] < (uint)DAT_000c2862 + (uint)DAT_000c285a) {
    uVar2 = uVar2 | 4;
  }
  if ((uVar1 & 0x10) != 0) {
    uVar2 = uVar2 | 8;
  }
  if ((uVar1 & 0x20) != 0) {
    uVar2 = uVar2 | 0x10;
  }
  return uVar2;
}

/* ---- FUN_00041cc0 @ 0x00041cc0  size=153 ---- */
uint FUN_00041cc0(void)

{
  uint uVar1;
  uint uVar2;
  ushort local_1c [2];
  ushort local_18 [2];
  
  uVar1 = FUN_00041a60(1,local_18,local_1c);
  uVar2 = 0;
  if ((uint)local_18[0] < (uint)DAT_000c2868 + (uint)DAT_000c2858) {
    uVar2 = 1;
  }
  else if ((int)((uint)DAT_000c2864 - (uint)DAT_000c2858) < (int)(uint)local_18[0]) {
    uVar2 = 2;
  }
  if ((uint)local_1c[0] < (uint)DAT_000c286a + (uint)DAT_000c285a) {
    uVar2 = uVar2 | 4;
  }
  if ((uVar1 & 0x40) != 0) {
    uVar2 = uVar2 | 8;
  }
  if ((uVar1 & 0x80) != 0) {
    uVar2 = uVar2 | 0x10;
  }
  return uVar2;
}

/* ---- FUN_00041e20 @ 0x00041e20  size=220 ---- */
uint FUN_00041e20(void)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  short local_1c [2];
  short local_18 [2];
  short local_14 [2];
  short local_10 [2];
  
  bVar1 = mouse_buttons();
  DAT_000f8462 = (ushort)(bVar1 & 1);
  bVar1 = mouse_buttons();
  DAT_000f8460 = (ushort)(bVar1 & 2);
  mouse_get_state(local_10,local_1c);
  uVar3 = 0;
  if ((DAT_000e5e44 != '\0') || (DAT_000e5e45 != '\0')) {
    mouse_motion_delta(local_14,local_18);
  }
  if (DAT_000e5e44 == '\0') {
    if (local_1c[0] < 0xa0) goto LAB_00041e97;
  }
  else if (local_18[0] < -4) {
LAB_00041e97:
    uVar3 = 4;
  }
  uVar2 = uVar3 | 1;
  if (DAT_000e5e45 == '\0') {
    if ((local_10[0] < 0x50) || (uVar2 = uVar3, local_10[0] < 0x231)) goto LAB_00041ed9;
  }
  else if ((local_14[0] < -6) || (uVar2 = uVar3, local_14[0] < 7)) goto LAB_00041ed9;
  uVar2 = uVar3 | 2;
LAB_00041ed9:
  if (DAT_000f8462 != 0) {
    uVar2 = uVar2 | 8;
  }
  if (DAT_000f8460 != 0) {
    uVar2 = uVar2 | 0x10;
  }
  return uVar2;
}

/* ---- FUN_00041ff0 @ 0x00041ff0  size=1 ---- */
void FUN_00041ff0(void)

{
  return;
}

/* ---- FUN_00043100 @ 0x00043100  size=62 ---- */
void FUN_00043100(void)

{
  int local_10;
  int local_c;
  
  melee_get_player_ships(&local_c,&local_10);
  if (local_c != 0) {
    entity_take_damage(local_c,'*');
  }
  if (local_10 != 0) {
    entity_take_damage(local_10,'*');
  }
  return;
}

/* ---- FUN_00044bb0 @ 0x00044bb0  size=42 ---- */
void FUN_00044bb0(int param_1)

{
  if (*(int *)(param_1 + 0x10) != 0) {
    (**(code **)(param_1 + 0x10))();
  }
  *(undefined4 *)(param_1 + 0x2f) = *(undefined4 *)(param_1 + 0x37);
  *(undefined4 *)(param_1 + 0x33) = *(undefined4 *)(param_1 + 0x3b);
  *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 0xf7d7 | 0x1000;
  return;
}

/* ---- FUN_000480a0 @ 0x000480a0  size=394 ---- */
int FUN_000480a0(undefined4 *param_1,undefined4 *param_2,byte param_3,short param_4)

{
  undefined4 uVar1;
  uint uVar2;
  undefined2 unaff_00000006;
  int iVar3;
  undefined4 *puVar4;
  undefined4 auStack_d4 [11];
  int local_a5;
  int local_a1;
  short local_8c;
  undefined4 local_80 [11];
  int local_51;
  int local_4d;
  short local_38;
  int local_2c [2];
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  undefined4 local_14;
  byte local_10;
  
  local_14 = CONCAT22(unaff_00000006,param_4);
  local_10 = param_3;
  if (((*(ushort *)(param_1 + 7) >> 8 & 4) != 0) && (*(ushort *)(param_1 + 8) < (ushort)param_3)) {
    local_10 = *(byte *)(param_1 + 8);
  }
  if (((*(ushort *)(param_2 + 7) >> 8 & 4) != 0) && (*(ushort *)(param_2 + 8) < (ushort)local_10)) {
    local_10 = *(byte *)(param_2 + 8);
  }
  vec_get((int)param_1 + 0x26,&local_18,&local_20);
  vec_get((int)param_2 + 0x26,&local_24,&local_1c);
  puVar4 = local_80;
  for (iVar3 = 0x14; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = *param_1;
    param_1 = param_1 + 1;
    puVar4 = puVar4 + 1;
  }
  *(undefined1 *)puVar4 = *(undefined1 *)param_1;
  uVar1 = local_14;
  puVar4 = auStack_d4;
  for (iVar3 = 0x14; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = *param_2;
    param_2 = param_2 + 1;
    puVar4 = puVar4 + 1;
  }
  *(undefined1 *)puVar4 = *(undefined1 *)param_2;
  local_38 = (short)uVar1;
  if (local_38 == 0) {
    local_38 = -1;
  }
  iVar3 = 1;
  local_8c = local_38;
  while( true ) {
    if ((int)(uint)local_10 < iVar3) {
      return 0;
    }
    uVar2 = melee_check_collision((int)local_80,(int)auStack_d4,1,local_2c);
    if ((short)uVar2 != 0) break;
    local_51 = coord_wrap_x(local_51 + local_18);
    local_4d = coord_wrap_y(local_4d + local_20);
    local_a5 = coord_wrap_x(local_a5 + local_24);
    iVar3 = iVar3 + 1;
    local_a1 = coord_wrap_y(local_a1 + local_1c);
  }
  return iVar3;
}

/* ---- FUN_00048230 @ 0x00048230  size=96 ---- */
undefined4 FUN_00048230(int param_1,char param_2)

{
  byte *pbVar1;
  int iVar2;
  uint uVar3;
  byte bVar4;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  bVar4 = param_2 - *(char *)(param_1 + 0x1e);
  if (0x10 < (byte)(bVar4 + 8)) {
    if (bVar4 == 0x80) {
      uVar3 = melee_rand('\0');
      if (((byte)uVar3 & 1) == 0x80) {
        bVar4 = 0xf0;
      }
      else {
        bVar4 = 0x10;
      }
    }
    if (bVar4 < 0x80) {
      pbVar1 = (byte *)(iVar2 + 0x16);
      *pbVar1 = *pbVar1 | 2;
      *(char *)(param_1 + 0x1e) = *(char *)(param_1 + 0x1e) + '\x01';
    }
    else {
      pbVar1 = (byte *)(iVar2 + 0x16);
      *pbVar1 = *pbVar1 | 1;
      *(char *)(param_1 + 0x1e) = *(char *)(param_1 + 0x1e) + -1;
    }
    return 1;
  }
  return 0;
}

/* ---- FUN_00048290 @ 0x00048290  size=129 ---- */
char FUN_00048290(int param_1,char param_2)

{
  int iVar1;
  char cVar2;
  byte bVar3;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((*(byte *)(iVar1 + 0x16) & 4) == 0) {
    if (((param_2 != *(char *)(param_1 + 0x26)) || ((*(ushort *)(iVar1 + 0x17) & 0xc0) == 0)) ||
       ((*(ushort *)(iVar1 + 0x17) >> 8 & 1) != 0)) {
      bVar3 = (param_2 - *(char *)(param_1 + 0x1e)) + 0x40;
      if (((0x37 < bVar3) && (bVar3 < 0x49)) ||
         (((*(ushort *)(iVar1 + 0x17) & 0x40) != 0 && (bVar3 < 0x81)))) {
        cVar2 = '\x01';
        goto LAB_000482ff;
      }
    }
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
LAB_000482ff:
  if (cVar2 != '\0') {
    ship_apply_thrust(param_1);
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 4;
  }
  return cVar2;
}

/* ---- FUN_00048320 @ 0x00048320  size=752 ---- */
void FUN_00048320(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  ushort uVar3;
  bool bVar4;
  char cVar5;
  char cVar6;
  byte bVar9;
  uint uVar7;
  uint uVar8;
  ushort uVar10;
  int iVar11;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined1 uStack_48;
  undefined4 local_44;
  undefined4 uStack_40;
  undefined1 uStack_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_1c;
  
  local_50 = *(undefined4 *)(param_1 + 0x26);
  uStack_4c = *(undefined4 *)(param_1 + 0x2a);
  uStack_48 = *(undefined1 *)(param_1 + 0x2e);
  vec_get_scaled((int)&local_50,&local_2c,&local_30,*(short *)((int)param_2 + 5));
  *(int *)(param_1 + 0x37) = *(int *)(param_1 + 0x2f) + local_2c;
  *(int *)(param_1 + 0x3b) = *(int *)(param_1 + 0x33) + local_30;
  iVar1 = *param_2;
  local_44 = *(undefined4 *)(iVar1 + 0x26);
  uStack_40 = *(undefined4 *)(iVar1 + 0x2a);
  uStack_3c = *(undefined1 *)(iVar1 + 0x2e);
  vec_get_scaled((int)&local_44,&local_34,&local_38,*(short *)((int)param_2 + 5));
  iVar2 = *(int *)(param_1 + 0x3b);
  iVar11 = *(int *)(iVar1 + 0x33) + local_38;
  uVar7 = coord_delta_wrap_x((*(int *)(iVar1 + 0x2f) + local_34) - *(int *)(param_1 + 0x37));
  uVar8 = coord_delta_wrap_y(iVar11 - iVar2);
  uVar7 = vec_angle_from_xy(uVar8,uVar7);
  cVar6 = (char)uVar7;
  local_1c = 0;
  if (*(char *)(param_1 + 0x23) == '\0') {
    local_1c = 3;
  }
  bVar4 = false;
  if ((*(char *)(param_1 + 0x25) == '\0') &&
     ((((*(ushort *)(iVar1 + 0x1c) & 4) != 0 ||
       ((*(ushort *)(iVar1 + 0x1c) & 3) == (*(ushort *)(param_1 + 0x1c) & 3))) ||
      (*(code **)(iVar1 + 0xc) == FUN_00049f30)))) {
    bVar4 = true;
  }
  cVar5 = cVar6 + -0x80;
  if (((*(ushort *)(iVar1 + 0x1c) & 4) != 0) && (*(byte *)(iVar1 + 0x22) < 0xb)) {
    local_28 = *(int *)(param_1 + 0x3f);
    iVar1 = *(int *)(iVar1 + 0x3f);
    if (((0x95 < *(ushort *)(local_28 + 0x47)) && (200 < *(ushort *)(local_28 + 0x49))) ||
       ((0x17 < *(ushort *)((int)param_2 + 5) &&
        ((((uint)*(byte *)(local_28 + 0x1d) * 2) / 3 < (uint)*(byte *)(iVar1 + 0x1d) ||
         ((*(ushort *)(iVar1 + 0x17) & 0x40) != 0)))))) {
      if (0x2c < *(ushort *)(local_28 + 0x47)) {
        uVar7 = CONCAT31((int3)uVar7,(char)param_2[1]) & 0xffff;
        cVar6 = -(char)param_2[1];
        uVar3 = CONCAT11(cVar6 + ' ' + cVar5,cVar6 + (char)local_44 + -0x50);
        for (uVar10 = 0x80; cVar6 = (char)(uVar7 >> 8), uVar10 < 0x401; uVar10 = uVar10 * 2) {
          bVar9 = (byte)(uVar3 >> 8);
          if (((((*(ushort *)(iVar1 + 0x29) & uVar10) != 0) && (bVar9 < 0x41)) &&
              ((local_34 != 0 || (local_38 != 0)))) && (cVar6 = cVar5, (uVar3 & 0xff) < 0x61))
          break;
          uVar7 = uVar7 & 0xffffff00;
          uVar3 = CONCAT11(bVar9 - 0x40,(char)uVar3 + -0x40);
        }
      }
      if (((cVar6 != cVar5) &&
          ((((local_34 != 0 || (local_38 != 0)) && (0x17 < *(ushort *)((int)param_2 + 5))) &&
           ((byte)((cVar6 - (char)local_44) + 0x20U) < 0x41)))) &&
         ((((byte)(((char)local_44 - (char)local_50) + 0x20U) < 0x41 &&
           ((((*(ushort *)(local_28 + 0x17) & 0x80) != 0 &&
             ((*(ushort *)(local_28 + 0x17) & 0x40) == 0)) ||
            ((*(ushort *)(iVar1 + 0x29) & 0x1000) != 0)))) ||
          ((byte)((cVar5 - *(char *)(param_1 + 0x1e)) + 0x20U) < 0x41)))) {
        cVar6 = cVar5;
      }
    }
  }
  if (local_1c != 0) {
    FUN_00048230(param_1,cVar6);
  }
  if (bVar4) {
    FUN_00048290(param_1,cVar6);
  }
  return;
}

/* ---- FUN_00048610 @ 0x00048610  size=1157 ---- */
void FUN_00048610(undefined4 *param_1,int *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  bool bVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  byte bVar7;
  ushort uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  ushort uVar12;
  char cVar13;
  int iVar14;
  bool bVar15;
  bool bVar16;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined1 uStack_58;
  undefined4 local_54;
  undefined4 uStack_50;
  undefined1 uStack_4c;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  undefined4 *local_38;
  int local_34;
  int local_28;
  char local_24;
  char local_20;
  byte local_18;
  
  uStack_60 = *(undefined4 *)((int)param_1 + 0x26);
  uStack_5c = *(undefined4 *)((int)param_1 + 0x2a);
  uStack_58 = *(undefined1 *)((int)param_1 + 0x2e);
  vec_get_scaled((int)&uStack_60,(int *)&local_3c,(int *)&local_40,*(short *)((int)param_2 + 5));
  *(uint *)((int)param_1 + 0x37) = *(int *)((int)param_1 + 0x2f) + local_3c;
  *(uint *)((int)param_1 + 0x3b) = *(int *)((int)param_1 + 0x33) + local_40;
  puVar1 = (undefined4 *)*param_2;
  local_54 = *(undefined4 *)((int)puVar1 + 0x26);
  uStack_50 = *(undefined4 *)((int)puVar1 + 0x2a);
  uStack_4c = *(undefined1 *)((int)puVar1 + 0x2e);
  local_38 = puVar1;
  vec_get_scaled((int)&local_54,(int *)&local_44,(int *)&local_48,*(short *)((int)param_2 + 5));
  iVar2 = *(int *)((int)param_1 + 0x3b);
  iVar14 = *(int *)((int)puVar1 + 0x33) + local_48;
  uVar9 = coord_delta_wrap_x((*(int *)((int)local_38 + 0x2f) + local_44) -
                             *(int *)((int)param_1 + 0x37));
  uVar10 = coord_delta_wrap_y(iVar14 - iVar2);
  uVar9 = vec_angle_from_xy(uVar10,uVar9);
  cVar5 = (char)uVar9;
  cVar4 = cVar5 + -0x80;
  uVar9 = vec_angle_from_xy(local_40 - local_48,local_3c - local_44);
  local_28 = 0;
  cVar13 = (char)uVar9;
  if (*(char *)((int)param_1 + 0x23) == '\0') {
    local_28 = 3;
  }
  bVar15 = *(char *)((int)param_1 + 0x25) == '\0';
  iVar2 = *(int *)((int)param_1 + 0x3f);
  bVar3 = bVar15;
  if (*(char *)((int)param_2 + 7) == '\x01') {
    if (cVar4 == (char)param_2[1]) {
      cVar5 = *(char *)((int)param_1 + 0x1e) - (char)param_2[1];
      uVar8 = CONCAT11(cVar5,cVar5) & 0x7fff;
      if ((char)(uVar8 >> 8) == '\0') {
        uVar9 = melee_rand('\0');
        bVar15 = (uVar9 & 1) != 0;
      }
      else {
        bVar15 = (byte)uVar8 < 0x80;
      }
      cVar5 = bVar15 + '\x01';
    }
    else if ((byte)(cVar4 - (char)param_2[1]) < 0x81) {
      cVar5 = '\x02';
    }
    else {
      cVar5 = '\x01';
    }
    if (cVar5 == '\x01') {
      local_20 = (char)param_2[1] + -0x30;
    }
    else {
      local_20 = (char)param_2[1] + '0';
    }
  }
  else {
    local_20 = cVar4;
    if (*(byte *)((int)local_38 + 0x22) < 0x65) {
      uVar8 = *(ushort *)(iVar2 + 0x49);
      local_18 = (cVar4 - (char)param_2[1]) + 0x20;
      local_24 = cVar5;
      if ((*(ushort *)(local_38 + 7) & 4) != 0) {
        local_34 = *(int *)((int)local_38 + 0x3f);
        cVar13 = (char)param_2[1];
        bVar7 = (' ' - cVar13) + cVar4;
        for (uVar12 = 0x80; uVar12 < 0x401; uVar12 = uVar12 * 2) {
          local_18 = bVar7;
          if (((((*(ushort *)(local_34 + 0x29) & uVar12) != 0) && (bVar7 < 0x41)) &&
              ((0 < (int)((local_44 ^ (int)local_44 >> 0x1f) - ((int)local_44 >> 0x1f)) ||
               (0 < (int)((local_48 ^ (int)local_48 >> 0x1f) - ((int)local_48 >> 0x1f)))))) &&
             ((byte)(((char)local_54 - cVar13) + 0xa0U) < 0x41)) {
            if ((uVar8 < 4000) && (*(ushort *)((int)param_2 + 5) < 0x21)) goto LAB_00048825;
            break;
          }
          cVar13 = cVar13 + '@';
          bVar7 = bVar7 - 0x40;
        }
        if ((*(ushort *)((int)param_2 + 5) < 9) &&
           (*(byte *)(iVar2 + 0x1d) <= *(byte *)(local_34 + 0x1d))) goto LAB_00048829;
      }
      if (((*(ushort *)(iVar2 + 0x17) & 0xc0) == 0) &&
         (iVar14 = FUN_000480a0(param_1,local_38,0x28,400), (short)iVar14 != 0)) {
        local_24 = *(char *)((int)param_1 + 0x1e);
        if ((0x40 < (byte)((cVar5 - local_24) + 0x20U)) && (local_18 < 0x41)) goto LAB_00048829;
      }
      else {
        iVar14 = FUN_000480a0(param_1,local_38,10,(short)((int)((uint)uVar8 * 3) >> 2));
        if ((char)iVar14 == '\0') goto LAB_00048829;
        if (((*(char *)(iVar2 + 0x1e) != *(char *)(iVar2 + 0x1d)) &&
            ((*(ushort *)(iVar2 + 0x17) & 0xc0) != 0)) &&
           ((uVar9 = vec_angle_from_xy(local_40,local_3c),
            (byte)((cVar4 - (char)uVar9) + 0x22U) < 0x45 ||
            (iVar11 = FUN_000480a0(param_1,local_38,0x1e,400), (short)iVar11 == 0)))) {
          bVar15 = false;
          goto LAB_00048829;
        }
        if (((char)iVar14 != '\x01') && (*(char *)(iVar2 + 0x1e) == *(char *)(iVar2 + 0x1d)))
        goto LAB_00048829;
        if (local_28 != 0) {
          FUN_00048230((int)param_1,cVar4);
          local_28 = 0;
        }
        uVar9 = vec_angle_from_xy(local_40,local_3c);
        if ((byte)((cVar5 - (char)uVar9) + 0x22U) < 0x45) {
          local_20 = *(char *)((int)param_1 + 0x1e);
        }
      }
    }
    else {
      cVar6 = cVar5 - *(char *)((int)param_1 + 0x1e);
      bVar7 = cVar6 + 0x40;
      bVar16 = *(char *)(iVar2 + 0x1e) == *(char *)(iVar2 + 0x1d);
      bVar3 = bVar16 && bVar15;
      local_20 = cVar5;
      if (((bVar7 < 0x81) && ((bVar7 != 0x40 || (local_20 = cVar13, cVar13 == cVar5)))) &&
         (((cVar6 == -0x40 || (bVar7 == 0x80)) ||
          ((local_20 = cVar4, !bVar16 || !bVar15 && ((bVar7 < 0x20 || (0x60 < bVar7)))))))) {
        local_20 = *(char *)((int)param_1 + 0x1e);
        if (0x80 < (byte)((*(char *)((int)param_1 + 0x1e) - cVar13) + 0x40U)) {
          local_20 = cVar13;
        }
        if (*(char *)((int)param_1 + 0x25) == '\0') {
          bVar3 = true;
        }
      }
    }
  }
LAB_00048825:
  bVar15 = bVar3;
  local_24 = local_20;
LAB_00048829:
  if (local_28 != 0) {
    FUN_00048230((int)param_1,local_24);
  }
  if (bVar15) {
    FUN_00048290((int)param_1,local_24);
  }
  return;
}

/* ---- FUN_00048aa0 @ 0x00048aa0  size=42 ---- */
void FUN_00048aa0(undefined4 *param_1,int *param_2)

{
  if (*(short *)((int)param_2 + 5) == 0) {
    *(undefined2 *)((int)param_2 + 5) = 1;
  }
  if (*(byte *)((int)param_2 + 7) != 0) {
    if (2 < *(byte *)((int)param_2 + 7)) {
      return;
    }
    FUN_00048610(param_1,param_2);
    return;
  }
  FUN_00048320((int)param_1,param_2);
  return;
}

/* ---- FUN_00048ad0 @ 0x00048ad0  size=304 ---- */
undefined4 FUN_00048ad0(undefined4 *param_1,undefined4 *param_2,short param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 auStack_98 [9];
  undefined1 local_72 [9];
  int local_69;
  int local_65;
  int local_61;
  int local_5d;
  int local_44 [6];
  int local_2c;
  int local_28;
  int iStack_20;
  undefined1 uStack_18;
  
  iVar3 = *(int *)((int)param_1 + 0x3f);
  puVar4 = auStack_98;
  for (iVar2 = 0x14; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *param_1;
    param_1 = param_1 + 1;
    puVar4 = puVar4 + 1;
  }
  *(undefined1 *)puVar4 = *(undefined1 *)param_1;
  vec_get((int)local_72,&local_28,&local_2c);
  local_69 = local_69 + local_28;
  local_65 = local_65 + local_2c;
  local_61 = local_69;
  local_5d = local_65;
  cVar1 = (**(code **)(iVar3 + 0x37))(auStack_98,local_44);
  iVar3 = 0;
  iStack_20 = 0;
  uStack_18 = 0;
  do {
    if (cVar1 <= iVar3) {
LAB_00048bbe:
      iVar2 = 0;
      _DAT_000c21f0 = 0xffffffff;
      _DAT_000c21f4 = 0xffffffff;
      for (iVar3 = 0; iVar3 < cVar1; iVar3 = iVar3 + 1) {
        melee_object_free(*(int *)((int)local_44 + iVar2));
        iVar2 = iVar2 + 4;
      }
      return CONCAT31(cVar1 >> 7,uStack_18);
    }
    puVar4 = *(undefined4 **)((int)local_44 + iStack_20);
    if (puVar4 != (undefined4 *)0x0) {
      if ((*(ushort *)(puVar4 + 7) & 8) != 0) {
        *(undefined4 *)((int)puVar4 + 0x37) = *(undefined4 *)((int)puVar4 + 0x2f);
        *(undefined4 *)((int)puVar4 + 0x3b) = *(undefined4 *)((int)puVar4 + 0x33);
      }
      _DAT_000c21f0 = 4;
      _DAT_000c21f4 = 0xf;
      iVar2 = FUN_000480a0(puVar4,param_2,*(byte *)(puVar4 + 8),param_3);
      if ((short)iVar2 != 0) {
        uStack_18 = 1;
        goto LAB_00048bbe;
      }
    }
    iStack_20 = iStack_20 + 4;
    iVar3 = iVar3 + 1;
  } while( true );
}

/* ---- FUN_00048c00 @ 0x00048c00  size=309 ---- */
void FUN_00048c00(undefined4 *param_1,int param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  bool bVar3;
  char cVar4;
  int iVar5;
  undefined4 uVar6;
  int *piVar7;
  short local_18;
  
  iVar2 = *(int *)((int)param_1 + 0x3f);
  if ((*(char *)((int)param_1 + 0x23) == '\0') || (*(char *)((int)param_1 + 0x25) == '\0')) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  cVar4 = '\x01';
  if ((*(char *)(iVar2 + 0x19) == '\0') &&
     (*(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xf7, (*(ushort *)(iVar2 + 0x29) & 4) == 0
     )) {
    cVar4 = '\0';
  }
  bVar1 = (&DAT_000c2828)[((int)((*(ushort *)(param_1 + 7) & 0xff) & 0xffffff02) >> 1) * 5];
  if (5 < bVar1) {
    if (bVar1 < 7) {
      local_18 = 0x50;
      goto LAB_00048c88;
    }
    if (bVar1 == 7) {
      local_18 = 0;
      goto LAB_00048c88;
    }
  }
  local_18 = 0xa0;
LAB_00048c88:
  iVar5 = FUN_00062380();
  if (iVar5 == 0x143) {
    param_3 = 1;
    *(undefined1 *)(param_2 + 7) = 0;
  }
  iVar5 = param_3 + -1;
  if (-1 < iVar5) {
    piVar7 = (int *)(iVar5 * 8 + param_2);
    do {
      if (*piVar7 != 0) {
        if ((!bVar3) &&
           ((((iVar5 != 2 || (*(char *)((int)piVar7 + 7) == '\0')) ||
             ((*(ushort *)(*piVar7 + 0x1c) >> 8 & 0x40) != 0)) || (0x2c < *(ushort *)(iVar2 + 0x47))
            ))) {
          FUN_00048aa0(param_1,piVar7);
          bVar3 = true;
        }
        if ((cVar4 == '\0') &&
           ((iVar5 == 0 || ((iVar5 == 2 && (*(char *)((int)piVar7 + 7) != '\x01')))))) {
          uVar6 = FUN_00048ad0(param_1,(undefined4 *)*piVar7,local_18);
          cVar4 = (char)uVar6;
          if (cVar4 != '\0') {
            *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 8;
          }
        }
      }
      iVar5 = iVar5 + -1;
      piVar7 = piVar7 + -2;
    } while (-1 < iVar5);
  }
  return;
}

/* ---- FUN_00048d40 @ 0x00048d40  size=58 ---- */
void FUN_00048d40(int param_1)

{
  short sVar1;
  short sVar2;
  
  sVar1 = (ushort)*(byte *)(param_1 + 0x1e) * (ushort)*(byte *)(param_1 + 0x1d);
  sVar2 = (short)*(char *)(param_1 + 0x25) + (short)*(char *)(param_1 + 0x23);
  if (sVar2 < 1) {
    sVar1 = sVar1 / 2;
  }
  else {
    sVar1 = sVar1 / sVar2;
  }
  *(short *)(param_1 + 0x47) = sVar1;
  return;
}

/* ---- FUN_00049660 @ 0x00049660  size=400 ---- */
int FUN_00049660(int param_1,char *param_2)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  ushort uVar10;
  int local_24;
  int local_20;
  
  uVar10 = 0xffff;
  iVar8 = *(int *)(param_1 + 0x43);
  local_20 = 0;
  if (iVar8 == 0) {
    local_24 = melee_object_first();
    goto LAB_0004979a;
  }
  local_24 = 0;
  do {
    if ((*(short *)(iVar8 + 0x20) != 0) && ('\0' < *(char *)(*(int *)(iVar8 + 0x3f) + 0x2b))) {
      if ((*(ushort *)(param_1 + 0x1c) >> 8 & 8) == 0) {
        iVar9 = *(int *)(iVar8 + 0x33);
        iVar2 = *(int *)(iVar8 + 0x2f) - *(int *)(param_1 + 0x2f);
        iVar6 = *(int *)(param_1 + 0x33);
      }
      else {
        iVar6 = *(int *)(param_1 + 0x3b);
        iVar2 = *(int *)(iVar8 + 0x37) - *(int *)(param_1 + 0x37);
        iVar9 = *(int *)(iVar8 + 0x3b);
      }
      uVar3 = coord_delta_wrap_x(iVar2);
      uVar4 = coord_delta_wrap_y(iVar9 - iVar6);
      uVar5 = vec_angle_from_xy(uVar4,uVar3);
      cVar7 = *param_2;
      iVar6 = ((uVar4 ^ (int)uVar4 >> 0x1f) - ((int)uVar4 >> 0x1f)) +
              ((uVar3 ^ (int)uVar3 >> 0x1f) - ((int)uVar3 >> 0x1f));
      if ((local_20 == 0) || (iVar6 < local_20)) {
        *(int *)(param_1 + 0x43) = iVar8;
        local_20 = iVar6;
        uVar10 = (ushort)(byte)((char)uVar5 - cVar7);
      }
    }
LAB_0004979a:
    do {
      do {
        iVar8 = local_24;
        if (iVar8 == 0) {
          if (0 < (short)uVar10) {
            if (uVar10 == 0x80) {
              uVar3 = melee_rand('\0');
              if ((uVar3 & 1) == 0) {
                cVar7 = -*(char *)(param_1 + 0x24);
              }
              else {
                cVar7 = *(char *)(param_1 + 0x24);
              }
              *param_2 = *param_2 + cVar7;
            }
            else if ((short)uVar10 < 0x80) {
              *param_2 = *param_2 + *(char *)(param_1 + 0x24);
            }
            else {
              *param_2 = *param_2 - *(char *)(param_1 + 0x24);
            }
          }
          return (int)(short)uVar10;
        }
        local_24 = *(int *)(iVar8 + 8);
      } while (((*(ushort *)(iVar8 + 0x1c) & 4) == 0) ||
              ((*(ushort *)(iVar8 + 0x1c) & 3) == (*(ushort *)(param_1 + 0x1c) & 3)));
      cVar7 = entity_get_class(iVar8);
      if ((cVar7 == '\x03') && (cVar7 = entity_get_color(iVar8), cVar7 == '\0')) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
    } while (!bVar1);
  } while( true );
}

/* ---- FUN_000497f0 @ 0x000497f0  size=761 ---- */
int FUN_000497f0(int param_1,char *param_2,undefined4 param_3)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint unaff_ECX;
  short sVar7;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  uint local_38;
  int local_34;
  int local_30;
  int local_2c;
  uint local_28;
  int local_24;
  undefined4 local_20;
  uint local_1c;
  undefined4 local_18;
  
  if ((*(ushort *)(param_1 + 0x1c) >> 8 & 8) == 0) {
    local_4c = *(int *)(param_1 + 0x2f);
    local_40 = *(int *)(param_1 + 0x33);
  }
  else {
    local_4c = *(int *)(param_1 + 0x37);
    local_40 = *(int *)(param_1 + 0x3b);
  }
  iVar4 = *(int *)(param_1 + 0x27);
  if (iVar4 < 0x800000) {
    uVar3 = (uint)((longlong)iVar4 * (longlong)iVar4);
    local_34 = (int)((uVar3 >> 0x10 |
                     (int)((ulonglong)((longlong)iVar4 * (longlong)iVar4) >> 0x20) << 0x10) +
                    (uint)((uVar3 >> 0xf & 1) != 0)) >> 0x10;
  }
  else {
    local_34 = (iVar4 >> 0x10) * (iVar4 >> 0x10);
  }
  iVar4 = *(int *)(param_1 + 0x2b);
  if (iVar4 < 0x800000) {
    uVar3 = (uint)((longlong)iVar4 * (longlong)iVar4);
    iVar4 = (int)((uVar3 >> 0x10 |
                  (int)((ulonglong)((longlong)iVar4 * (longlong)iVar4) >> 0x20) << 0x10) +
                 (uint)((uVar3 >> 0xf & 1) != 0)) >> 0x10;
  }
  else {
    iVar4 = (iVar4 >> 0x10) * (iVar4 >> 0x10);
  }
  local_34 = local_34 + iVar4;
  iVar4 = *(int *)(param_1 + 0x43);
  local_3c = 0;
  local_20 = 0xffffffff;
  if (iVar4 == 0) {
    iVar5 = melee_object_first();
    goto LAB_00049a8b;
  }
  local_30 = 0;
  do {
    iVar5 = local_30;
    if ((*(short *)(iVar4 + 0x20) != 0) && ('\0' < *(char *)(*(int *)(iVar4 + 0x3f) + 0x2b))) {
      if ((*(ushort *)(iVar4 + 0x1c) >> 8 & 8) == 0) {
        local_24 = *(int *)(iVar4 + 0x2f);
        local_2c = *(int *)(iVar4 + 0x33);
      }
      else {
        local_24 = *(int *)(iVar4 + 0x37);
        local_2c = *(int *)(iVar4 + 0x3b);
      }
      vec_get(iVar4 + 0x26,&local_54,&local_58);
      local_1c = 1;
      while( true ) {
        local_28 = local_1c & 0xffff;
        if (0x40 < (ushort)local_1c) break;
        iVar6 = coord_wrap_x(local_24 + local_54);
        iVar5 = local_40;
        local_48 = iVar6;
        local_24 = iVar6;
        local_44 = coord_wrap_y(local_2c + local_58);
        local_2c = local_44;
        melee_draw_world_line(local_4c,iVar5,iVar6,local_44,0xe);
        iVar5 = local_40;
        uVar3 = coord_delta_wrap_x(local_48 - local_4c);
        local_38 = uVar3;
        unaff_ECX = coord_delta_wrap_y(local_44 - iVar5);
        local_50 = (int)((uVar3 ^ (int)uVar3 >> 0x1f) - ((int)uVar3 >> 0x1f)) >> 0x10;
        iVar5 = (int)((unaff_ECX ^ (int)unaff_ECX >> 0x1f) - ((int)unaff_ECX >> 0x1f)) >> 0x10;
        if ((uint)(iVar5 * iVar5 + local_50 * local_50) <= local_28 * local_28 * local_34) break;
        local_1c = local_1c + 1;
      }
      uVar3 = vec_angle_from_xy(unaff_ECX,local_38);
      local_18 = CONCAT22((short)(uVar3 >> 0x10),(ushort)(byte)((char)uVar3 - *param_2));
      iVar6 = ((unaff_ECX ^ (int)unaff_ECX >> 0x1f) - ((int)unaff_ECX >> 0x1f)) +
              ((local_38 ^ (int)local_38 >> 0x1f) - ((int)local_38 >> 0x1f));
      iVar5 = local_30;
      if ((local_3c == 0) || (iVar6 < local_3c)) {
        *(int *)(param_1 + 0x43) = iVar4;
        local_3c = iVar6;
        local_20 = local_18;
      }
    }
LAB_00049a8b:
    do {
      do {
        iVar4 = iVar5;
        if (iVar4 == 0) {
          sVar7 = (short)local_20;
          if (0 < sVar7) {
            if (sVar7 == 0x80) {
              uVar3 = melee_rand('\0');
              if ((uVar3 & 1) == 0) {
                cVar2 = -*(char *)(param_1 + 0x24);
              }
              else {
                cVar2 = *(char *)(param_1 + 0x24);
              }
              *param_2 = *param_2 + cVar2;
            }
            else if (sVar7 < 0x80) {
              *param_2 = *param_2 + *(char *)(param_1 + 0x24);
            }
            else {
              *param_2 = *param_2 - *(char *)(param_1 + 0x24);
            }
          }
          return (int)(short)local_20;
        }
        local_30 = *(int *)(iVar4 + 8);
        iVar5 = local_30;
      } while ((((*(ushort *)(iVar4 + 0x1c) & 4) == 0) &&
               (((*(ushort *)(param_1 + 0x1c) & 4) == 0 ||
                ((*(ushort *)(iVar4 + 0x1c) >> 8 & 0xc0) == 0)))) ||
              ((*(ushort *)(iVar4 + 0x1c) & 3) == (*(ushort *)(param_1 + 0x1c) & 3)));
      cVar2 = entity_get_class(iVar4);
      if ((cVar2 == '\x03') && (cVar2 = entity_get_color(iVar4), cVar2 == '\0')) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
      iVar5 = local_30;
    } while (!bVar1);
  } while( true );
}

/* ---- FUN_00049f30 @ 0x00049f30  size=152 ---- */
void FUN_00049f30(int param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  char local_10 [4];
  
  bVar1 = entity_get_color(param_1);
  entity_set_color(param_1,bVar1 ^ 8);
  iVar3 = *(int *)(param_1 + 0x43);
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  if (iVar3 == 0) {
    iVar2 = *(int *)(param_1 + 0x3f);
    if ((iVar2 == 0) || (*(char *)(iVar2 + 0x2b) == '\0')) {
      local_10[0] = '\0';
      FUN_00049660(param_1,local_10);
    }
    else {
      *(undefined4 *)(param_1 + 0x43) = *(undefined4 *)(iVar2 + 0x12);
    }
  }
  if (iVar3 != 0) {
    iVar2 = coord_delta_wrap_x(*(int *)(iVar3 + 0x2f) - *(int *)(param_1 + 0x2f));
    if (iVar2 < 1) {
      if (iVar2 < 0) {
        *(int *)(param_1 + 0x37) = *(int *)(param_1 + 0x37) + -0x40000;
      }
    }
    else {
      *(short *)(param_1 + 0x39) = *(short *)(param_1 + 0x39) + 4;
    }
    iVar3 = coord_delta_wrap_y(*(int *)(iVar3 + 0x33) - *(int *)(param_1 + 0x33));
    if (iVar3 < 1) {
      if (iVar3 < 0) {
        *(int *)(param_1 + 0x3b) = *(int *)(param_1 + 0x3b) + -0x40000;
      }
    }
    else {
      *(short *)(param_1 + 0x3d) = *(short *)(param_1 + 0x3d) + 4;
    }
  }
  return;
}
