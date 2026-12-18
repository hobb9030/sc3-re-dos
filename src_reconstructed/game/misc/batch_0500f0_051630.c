/* ==================================================================
 * src_reconstructed/game/misc/batch_0500f0_051630.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_000500f0@000500f0, FUN_00050100@00050100, FUN_00050120@00050120, FUN_000501e0@000501e0, FUN_00050220@00050220, FUN_000502e0@000502e0, FUN_00050400@00050400, FUN_000504b0@000504b0, FUN_00050520@00050520, FUN_00050530@00050530, FUN_00050550@00050550, FUN_00050700@00050700, FUN_00050770@00050770, FUN_00050800@00050800, FUN_00050860@00050860, FUN_000508a0@000508a0, FUN_00050a30@00050a30, FUN_00050a70@00050a70, FUN_00050b70@00050b70, FUN_00050c60@00050c60, FUN_00050df0@00050df0, FUN_00050e30@00050e30, FUN_00051000@00051000, FUN_00051490@00051490, FUN_00051630@00051630
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_000500f0 @ 0x000500f0  size=8 ---- */
void FUN_000500f0(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1e) = 5;
  return;
}

/* ---- FUN_00050100 @ 0x00050100  size=3 ---- */
undefined1 FUN_00050100(void)

{
  return 0x14;
}

/* ---- FUN_00050120 @ 0x00050120  size=190 ---- */
void FUN_00050120(int param_1)

{
  int iVar1;
  byte local_10 [4];
  
  if (*(byte *)(param_1 + 0x1f) < *(byte *)(param_1 + 0x22)) {
    *(ushort *)(param_1 + 0x20) = (ushort)*(byte *)(param_1 + 0x1f) * 0xd;
  }
  else {
    *(char *)(param_1 + 0x1f) =
         (char)((ulonglong)(longlong)(int)((uint)*(ushort *)(param_1 + 0x20) * 10 + 0x81) / 0x82);
  }
  *(undefined1 *)(param_1 + 0x22) = *(undefined1 *)(param_1 + 0x1f);
  iVar1 = 10 - (*(ushort *)(param_1 + 0x20) + 0xc) / 0xd;
  if ((short)iVar1 != (short)*(char *)(param_1 + 0x50)) {
    *(char *)(param_1 + 0x50) = (char)iVar1;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  }
  if (*(char *)(param_1 + 0x23) == '\0') {
    local_10[0] = *(byte *)(param_1 + 0x26);
    iVar1 = FUN_00049660(param_1,(char *)local_10);
    if (0 < iVar1) {
      vec_set_polar((byte *)(param_1 + 0x26),0x400000,local_10[0]);
    }
    *(undefined1 *)(param_1 + 0x23) = 1;
  }
  else {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
  }
  return;
}

/* ---- FUN_000501e0 @ 0x000501e0  size=63 ---- */
void FUN_000501e0(int param_1)

{
  int iVar1;
  
  if (*(ushort *)(param_1 + 0x20) < (ushort)*(byte *)(param_1 + 0x25)) {
    entity_prev_frame(param_1);
  }
  else {
    entity_next_frame(param_1);
  }
  iVar1 = *(int *)(param_1 + 0x43);
  if (iVar1 != 0) {
    *(undefined4 *)(param_1 + 0x37) = *(undefined4 *)(iVar1 + 0x37);
    *(undefined4 *)(param_1 + 0x3b) = *(undefined4 *)(iVar1 + 0x3b);
  }
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  return;
}

/* ---- FUN_00050220 @ 0x00050220  size=185 ---- */
void FUN_00050220(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  byte bVar1;
  short sVar2;
  undefined4 *puVar3;
  ushort local_14;
  
  bVar1 = *(byte *)(param_1 + 0x22);
  if ((*(int *)(param_2 + 0x3f) != *(int *)(param_1 + 0x3f)) ||
     ((*(ushort *)(param_2 + 0x1c) & 4) != 0)) {
    puVar3 = projectile_impact(param_1,param_2,param_6,param_1,param_5,param_6);
    if (puVar3 != (undefined4 *)0x0) {
      *(undefined4 *)((int)puVar3 + 0x3f) = *(undefined4 *)(param_1 + 0x3f);
      if ((*(ushort *)(param_2 + 0x1c) & 4) == 0) {
        *(uint *)((int)puVar3 + 0x43) = (*(ushort *)(param_2 + 0x1c) & 0xff) & 0xffffff04;
      }
      else {
        *(int *)((int)puVar3 + 0x43) = param_2;
      }
      local_14 = (ushort)bVar1;
      sVar2 = (short)((ulonglong)(longlong)((short)local_14 * 8 + 9) / 10);
      *(undefined4 *)((int)puVar3 + 0x2f) = *(undefined4 *)(param_2 + 0x2f);
      *(undefined4 *)((int)puVar3 + 0x33) = *(undefined4 *)(param_2 + 0x33);
      if (sVar2 == 0) {
        sVar2 = 1;
      }
      *(char *)((int)puVar3 + 0x25) = (char)sVar2;
      *(short *)(puVar3 + 8) = sVar2 * 2 + -1;
      puVar3[3] = FUN_000501e0;
      entity_set_sprite_set((int)puVar3,0x3a);
    }
  }
  return;
}

/* ---- FUN_000502e0 @ 0x000502e0  size=90 ---- */
void FUN_000502e0(undefined4 *param_1,int *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  ushort local_18;
  
  if ((param_2[4] != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
    iVar2 = param_2[4];
    local_18 = *(ushort *)(iVar2 + 0x1c) & 0x400;
    if ((local_18 == 0) || ((*(ushort *)(iVar2 + 0x1c) >> 8 & 0x40) != 0)) {
      *(undefined1 *)((int)param_2 + 0x17) = 0;
    }
    else {
      *(undefined1 *)((int)param_2 + 0x17) = 1;
    }
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  iVar2 = *(int *)((int)param_1 + 0x3f);
  if (*(char *)((int)param_2 + 0x17) == '\0') {
    *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xfb;
  }
  if (((*(char *)(iVar2 + 0x19) == '\0') && (*param_2 != 0)) &&
     ((*(ushort *)((int)param_2 + 5) < 0x11 || (*(char *)(iVar2 + 0x2b) == *(char *)(iVar2 + 0x2c)))
     )) {
    cVar1 = *(char *)((int)param_1 + 0x26);
    uVar3 = vec_angle_from_xy(*(int *)(*param_2 + 0x33) - *(int *)((int)param_1 + 0x33),
                              *(int *)(*param_2 + 0x2f) - *(int *)((int)param_1 + 0x2f));
    if (((byte)(((char)uVar3 - *(char *)((int)param_1 + 0x1e)) + 0x40U) < 0x81) &&
       (((*(ushort *)(iVar2 + 0x17) & 0x140) == 0 ||
        ((byte)(((char)uVar3 - (cVar1 + -0x80)) + 0x20U) < 0x41)))) {
      *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 8;
    }
  }
  if (*(char *)(iVar2 + 0x1a) == '\0') {
    *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xef;
    *(undefined2 *)(iVar2 + 0x49) = 0xc80;
    if (((*(char *)(iVar2 + 0x2b) < *(char *)(iVar2 + 0x2c)) &&
        (*(undefined2 *)(iVar2 + 0x49) = 0x1040, '\'' < *(char *)(iVar2 + 0x2d))) &&
       ((*(byte *)(iVar2 + 0x16) & 8) == 0)) {
      *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 0x10;
    }
  }
  return;
}

/* ---- FUN_00050400 @ 0x00050400  size=167 ---- */
undefined4 FUN_00050400(int param_1,int *param_2)

{
  int iVar1;
  undefined4 *puVar2;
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
  local_24 = *(ushort *)(param_1 + 0x1c) & 3 | 0x8000;
  local_1e = 10;
  local_1c = 10;
  local_19 = 0x82;
  local_22 = 0x57;
  local_20 = 0x20;
  local_17 = FUN_00050120;
  local_13 = 0;
  local_11 = 0x39;
  local_10 = 0;
  puVar2 = weapon_spawn_missile(&local_2c);
  *param_2 = (int)puVar2;
  puVar2[5] = FUN_00050220;
  iVar1 = *param_2;
  *(undefined1 *)(iVar1 + 0x23) = 3;
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

/* ---- FUN_000504b0 @ 0x000504b0  size=110 ---- */
void FUN_000504b0(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) &&
     (*(char *)(iVar1 + 0x2b) < *(char *)(iVar1 + 0x2c))) {
    cVar2 = ship_add_energy(iVar1,-0x28);
    if (cVar2 != '\0') {
      play_sfx(0xe9d,1);
      iVar3 = (int)*(char *)(iVar1 + 0x2c) - (int)*(char *)(iVar1 + 0x2b);
      cVar2 = (char)iVar3;
      if (3 < iVar3) {
        cVar2 = '\x04';
      }
      ship_add_crew(iVar1,cVar2);
      *(undefined1 *)(iVar1 + 0x1a) = *(undefined1 *)(iVar1 + 0x27);
    }
  }
  return;
}

/* ---- FUN_00050520 @ 0x00050520  size=8 ---- */
void FUN_00050520(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x20) = 10;
  return;
}

/* ---- FUN_00050530 @ 0x00050530  size=3 ---- */
undefined1 FUN_00050530(void)

{
  return 0x14;
}

/* ---- FUN_00050550 @ 0x00050550  size=422 ---- */
undefined4 FUN_00050550(int param_1)

{
  byte *pbVar1;
  bool bVar2;
  longlong lVar3;
  longlong lVar4;
  bool bVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  
  if (((*(ushort *)(param_1 + 0x1c) & 0x50) == 0) && (100 < *(byte *)(param_1 + 0x22) + 1)) {
    bVar5 = true;
  }
  else {
    bVar5 = false;
  }
  iVar6 = melee_object_first();
  do {
    if (iVar6 == 0) {
      return 0;
    }
    if (((iVar6 != param_1) && ((*(ushort *)(iVar6 + 0x1c) & 0x50) == 0)) &&
       (bVar2 = 100 < *(byte *)(iVar6 + 0x22) + 1, bVar2 != bVar5)) {
      if ((*(ushort *)(param_1 + 0x1c) >> 8 & 8) == 0) {
        iVar11 = *(int *)(param_1 + 0x2f) - *(int *)(iVar6 + 0x2f);
        iVar12 = *(int *)(param_1 + 0x33) - *(int *)(iVar6 + 0x33);
      }
      else {
        iVar11 = *(int *)(param_1 + 0x37) - *(int *)(iVar6 + 0x37);
        iVar12 = *(int *)(param_1 + 0x3b) - *(int *)(iVar6 + 0x3b);
      }
      iVar11 = coord_delta_wrap_x(iVar11);
      iVar11 = (iVar11 + (iVar11 >> 0x1f) * -4) - (uint)((iVar11 >> 0x1f) << 1 < 0);
      iVar12 = coord_delta_wrap_y(iVar12);
      iVar12 = (iVar12 + (iVar12 >> 0x1f) * -4) - (uint)((iVar12 >> 0x1f) << 1 < 0);
      iVar10 = iVar11 >> 0x12;
      iVar7 = iVar12 >> 0x12;
      iVar8 = (int)DAT_000c1216 * (int)DAT_000c1216;
      if (iVar10 * iVar10 + iVar7 * iVar7 <= iVar8) {
        if (bVar2) {
          return CONCAT31((int3)((uint)iVar8 >> 8),1);
        }
        uVar9 = vec_angle_from_xy(iVar12 >> 2,iVar11 >> 2);
        lVar3 = (longlong)((int)DAT_000c1214 << 0x10) *
                (longlong)*(int *)(&DAT_000c2220 + (uVar9 & 0xff) * 4);
        lVar4 = (longlong)((int)DAT_000c1214 << 0x10) *
                (longlong)
                *(int *)(&DAT_000c2220 + ((ushort)((short)(uVar9 & 0xff) + 0x40) & 0xff) * 4);
        vec_add((undefined1 *)(iVar6 + 0x26),
                (uint)lVar4 >> 0x10 | (int)((ulonglong)lVar4 >> 0x20) << 0x10,
                (uint)lVar3 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10);
        if ((*(ushort *)(iVar6 + 0x1c) & 4) != 0) {
          pbVar1 = (byte *)(*(int *)(iVar6 + 0x3f) + 0x17);
          *pbVar1 = *pbVar1 & 0x7f;
          pbVar1 = (byte *)(*(int *)(iVar6 + 0x3f) + 0x18);
          *pbVar1 = *pbVar1 | 1;
        }
      }
    }
    if (iVar6 == 0) {
      iVar6 = 0;
    }
    else {
      iVar6 = *(int *)(iVar6 + 8);
    }
  } while( true );
}

/* ---- FUN_00050700 @ 0x00050700  size=108 ---- */
undefined4 FUN_00050700(int param_1)

{
  int iVar1;
  uint uVar2;
  int aiStack_1c [2];
  
  iVar1 = melee_object_first();
  while( true ) {
    if (iVar1 == 0) {
      return 0;
    }
    if ((iVar1 != param_1) &&
       ((((*(ushort *)(iVar1 + 0x1c) & 0x50) == 0 || ((*(ushort *)(iVar1 + 0x1c) & 4) != 0)) &&
        (uVar2 = melee_check_collision(param_1,iVar1,1,aiStack_1c), (short)uVar2 != 0)))) break;
    if (iVar1 == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = *(int *)(iVar1 + 8);
    }
  }
  return CONCAT31((int3)(uVar2 >> 8),1);
}

/* ---- FUN_00050770 @ 0x00050770  size=144 ---- */
undefined4 * FUN_00050770(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = melee_object_new("PLANET");
  *(undefined1 *)((int)puVar1 + 0x1f) = 200;
  *(undefined2 *)(puVar1 + 7) = 8;
  *(undefined2 *)(puVar1 + 8) = 2;
  entity_set_class((int)puVar1,4);
  entity_set_sprite_set((int)puVar1,2);
  puVar1[5] = ship_on_hit;
  puVar1[4] = FUN_00050550;
  vec_zero((undefined1 *)((int)puVar1 + 0x26));
  do {
    do {
      *(undefined4 *)((int)puVar1 + 0x2f) = 0x36b00000;
      *(undefined4 *)((int)puVar1 + 0x33) = 0x36b00000;
      *(undefined4 *)((int)puVar1 + 0x37) = *(undefined4 *)((int)puVar1 + 0x2f);
      *(undefined4 *)((int)puVar1 + 0x3b) = *(undefined4 *)((int)puVar1 + 0x33);
      uVar2 = FUN_00050550((int)puVar1);
    } while ((char)uVar2 != '\0');
    uVar2 = FUN_00050700((int)puVar1);
  } while ((char)uVar2 != '\0');
  *(undefined1 *)((int)puVar1 + 0x22) = *(undefined1 *)((int)puVar1 + 0x1f);
  melee_object_append((int)puVar1);
  return puVar1;
}

/* ---- FUN_00050800 @ 0x00050800  size=92 ---- */
undefined4 * FUN_00050800(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = melee_object_new("ASTEROID RUBBLE");
  melee_object_append((int)puVar1);
  *(undefined2 *)(puVar1 + 7) = 0x448;
  *(undefined2 *)(puVar1 + 8) = 5;
  *(undefined1 *)((int)puVar1 + 0x23) = 0;
  entity_set_class((int)puVar1,4);
  entity_set_sprite_set((int)puVar1,5);
  *(undefined4 *)((int)puVar1 + 0x2f) = *(undefined4 *)(param_1 + 0x2f);
  *(undefined4 *)((int)puVar1 + 0x33) = *(undefined4 *)(param_1 + 0x33);
  puVar1[3] = entity_play_animation;
  puVar1[6] = FUN_000508a0;
  return puVar1;
}

/* ---- FUN_00050860 @ 0x00050860  size=64 ---- */
void FUN_00050860(int param_1)

{
  if (*(char *)(param_1 + 0x23) != '\0') {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
    return;
  }
  if ((*(byte *)(param_1 + 0x25) & 0x80) == 0) {
    entity_next_frame(param_1);
  }
  else {
    entity_prev_frame(param_1);
  }
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  *(byte *)(param_1 + 0x23) = *(byte *)(param_1 + 0x25) & 0x7f;
  return;
}

/* ---- FUN_000508a0 @ 0x000508a0  size=398 ---- */
undefined4 * FUN_000508a0(void)

{
  byte bVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int unaff_EBP;
  int iVar6;
  int unaff_EDI;
  int iStack_20;
  int iStack_1c;
  
  puVar2 = melee_object_new("ASTEROID");
  *(undefined1 *)((int)puVar2 + 0x1f) = 1;
  *(undefined1 *)((int)puVar2 + 0x22) = 3;
  *(undefined2 *)(puVar2 + 7) = 8;
  *(undefined2 *)(puVar2 + 8) = 1;
  entity_set_class((int)puVar2,4);
  uVar3 = melee_rand('\x01');
  iVar5 = 0;
  entity_set_sprite_set((int)puVar2,(uint)(byte)(((uVar3 & 1) == 0) + 3));
  melee_get_player_ships(&iStack_1c,&iStack_20);
  iVar6 = 0;
  if (iStack_1c != 0) {
    iVar5 = *(int *)(iStack_1c + 0x2f);
    unaff_EBP = *(int *)(iStack_1c + 0x33);
    iVar6 = unaff_EBP;
    unaff_EDI = iVar5;
  }
  if (iStack_20 != 0) {
    iVar5 = *(int *)(iStack_20 + 0x2f);
    iVar6 = *(int *)(iStack_20 + 0x33);
  }
  if (iStack_1c == 0) {
    unaff_EBP = iVar6;
    unaff_EDI = iVar5;
  }
  uVar3 = melee_rand('\x01');
  if ((uVar3 & 1) == 0) {
    uVar3 = melee_rand('\x01');
    *(int *)((int)puVar2 + 0x2f) = (int)(short)uVar3 % 10000 << 0x10;
    iVar5 = coord_wrap_y((iVar6 + unaff_EBP) / 2 + 0x13880000);
    *(int *)((int)puVar2 + 0x33) = iVar5;
  }
  else {
    iVar5 = coord_wrap_y((unaff_EDI + iVar5) / 2 + 0x13880000);
    *(int *)((int)puVar2 + 0x33) = iVar5;
    uVar3 = melee_rand('\x01');
    *(int *)((int)puVar2 + 0x33) = (int)(short)uVar3 % 10000 << 0x10;
  }
  uVar3 = FUN_0006171c();
  uVar4 = melee_rand('\x01');
  vec_set_polar((byte *)((int)puVar2 + 0x26),((short)(ushort)((byte)uVar4 & 7) * 4 + 0x10) * 0x10000
                ,(byte)uVar3);
  uVar3 = FUN_0006171c();
  bVar1 = (byte)uVar3 & 3;
  *(byte *)((int)puVar2 + 0x25) = bVar1;
  *(byte *)((int)puVar2 + 0x23) = bVar1;
  uVar3 = melee_rand('\x01');
  puVar2[3] = FUN_00050860;
  puVar2[6] = FUN_00050800;
  *(byte *)((int)puVar2 + 0x25) = *(byte *)((int)puVar2 + 0x25) | (byte)uVar3 & 0x80;
  puVar2[5] = ship_on_hit;
  melee_object_append((int)puVar2);
  return puVar2;
}

/* ---- FUN_00050a30 @ 0x00050a30  size=56 ---- */
void FUN_00050a30(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  if ((*(ushort *)(param_1 + 0x1c) & 3) != (*(ushort *)(param_2 + 0x1c) & 3)) {
    projectile_impact(param_1,param_2,param_6,param_5,param_5,param_6);
  }
  return;
}

/* ---- FUN_00050a70 @ 0x00050a70  size=244 ---- */
undefined4 FUN_00050a70(int param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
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
  uint local_14;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  local_34 = *(int *)(param_1 + 0x37);
  local_30 = *(undefined4 *)(param_1 + 0x3b);
  local_19 = 0x3c;
  local_18 = 0x3e;
  iVar2 = *(int *)(param_1 + 8);
  if (((*(char *)(iVar2 + 0x23) == '\0') &&
      (local_14 = *(ushort *)(iVar1 + 0x17) & 0x10, (short)local_14 != 0)) &&
     (local_14 = *(ushort *)(iVar1 + 0x17) & 3, (short)local_14 != 0)) {
    if ((*(ushort *)(iVar1 + 0x17) & 2) == 0) {
      *(char *)(iVar2 + 0x25) = *(char *)(iVar2 + 0x25) + -0x10;
    }
    else {
      *(char *)(iVar2 + 0x25) = *(char *)(iVar2 + 0x25) + '\x10';
    }
    *(undefined1 *)(iVar2 + 0x23) = 4;
  }
  local_22 = *(char *)(param_1 + 0x1e) + *(char *)(iVar2 + 0x25);
  local_28 = 0x78;
  local_26 = 2;
  local_24 = 3;
  local_2a = 0x26;
  local_2c = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_1f = 0;
  local_21 = 0xc;
  local_1b = 1;
  puVar3 = weapon_spawn_missile(&local_34);
  *param_2 = puVar3;
  puVar3[5] = FUN_00050a30;
  return 1;
}

/* ---- FUN_00050b70 @ 0x00050b70  size=240 ---- */
uint FUN_00050b70(int param_1,byte param_2)

{
  uint uVar1;
  uint uVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  char acStack_9c [128];
  char local_1c [12];
  
  if (*(char *)(*(int *)(param_1 + 0x3f) + 0x1c) == '\0') {
    cVar3 = '\b';
  }
  else {
    cVar3 = '\f';
  }
  while (cVar3 = cVar3 + -1, cVar3 != -1) {
    local_1c[cVar3] = '\0';
  }
  uVar1 = melee_object_last();
  uVar5 = (uint)param_2 << 8;
  uVar2 = uVar1;
  while (uVar4 = uVar2, uVar4 != 0) {
    if (uVar4 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = *(uint *)(uVar4 + 4);
    }
    uVar1 = entity_get_sprite_set_idx(uVar4);
    if (((((char)uVar1 == '=') &&
         (uVar1 = (*(ushort *)(param_1 + 0x1c) & 0xff) & 0xffffff03,
         (*(ushort *)(uVar4 + 0x1c) & 3) == uVar1)) && (*(short *)(uVar4 + 0x20) != 0)) &&
       (uVar1 = *(ushort *)(uVar4 + 0x1c) & 0x410, (*(ushort *)(uVar4 + 0x1c) & 0x410) == 0)) {
      if ((*(ushort *)(uVar4 + 0x1c) & 0x40) != 0) {
        local_1c[*(byte *)(uVar4 + 0x23)] = '\x01';
      }
      if (*(char *)(*(int *)(param_1 + 0x3f) + 0x1c) == '\0') {
        uVar4 = 8;
      }
      else {
        uVar4 = 0xc;
      }
      cVar3 = (char)uVar5 + '\x01';
      uVar5 = CONCAT31((int3)(uVar5 >> 8),cVar3);
      uVar1 = (uint)cVar3;
      if (uVar1 == uVar4) {
        uVar2 = 0;
      }
    }
  }
  if ((char)(uVar5 >> 8) != '\0') {
    uVar5 = 0;
    while (local_1c[(char)uVar5] != '\0') {
      uVar5 = (uint)(byte)((char)uVar5 + 1);
    }
  }
  return CONCAT31((int3)(uVar1 >> 8),(char)uVar5);
}

/* ---- FUN_00050c60 @ 0x00050c60  size=39 ---- */
void FUN_00050c60(undefined4 *param_1,int *param_2,int param_3)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  char acStack_14 [4];
  
  if (param_1 == (undefined4 *)0x0) {
    iVar4 = 0;
  }
  else {
    iVar4 = param_1[2];
  }
  *(char *)(iVar4 + 0x23) = *(char *)(iVar4 + 0x23) + '\x01';
  FUN_00048c00(param_1,(int)param_2,param_3);
  *(char *)(iVar4 + 0x23) = *(char *)(iVar4 + 0x23) + -1;
  iVar1 = *(int *)((int)param_1 + 0x3f);
  if (*param_2 == 0) {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) & 0xef;
  }
  else if (*(char *)(iVar1 + 0x1a) != '\x01') {
    if ((((*(char *)((int)param_1 + 0x23) == '\0') && (*(char *)((int)param_2 + 7) == '\x02')) &&
        (*(ushort *)((int)param_2 + 5) < 0x18)) &&
       ((((*(ushort *)(iVar1 + 0x17) & 0xc0) != 0 && ((*(byte *)(iVar1 + 0x16) & 4) == 0)) &&
        (uVar3 = vec_angle_from_xy(*(int *)(*param_2 + 0x3b) - *(int *)((int)param_1 + 0x3b),
                                   *(int *)(*param_2 + 0x37) - *(int *)((int)param_1 + 0x37)),
        0x5f < (byte)((*(char *)((int)param_1 + 0x26) - (char)uVar3) + 0x30U))))) {
      *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) & 0xfc;
    }
    bVar2 = *(byte *)(iVar1 + 0x16);
    *(byte *)(iVar1 + 0x16) = bVar2 & 0xef;
    if (((*(char *)((int)param_1 + 0x23) == '\0') && ((bVar2 & 0xb) == 0)) &&
       (*(char *)(iVar4 + 0x23) == '\0')) {
      acStack_14[0] = *(char *)((int)param_1 + 0x1e) + *(char *)(iVar4 + 0x25);
      iVar4 = FUN_00049660(iVar4,acStack_14);
      bVar2 = (byte)iVar4;
      if (bVar2 != 0) {
        *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 0x10;
        if (bVar2 == 0x80) {
          uVar3 = melee_rand('\0');
          bVar2 = ((byte)uVar3 & 1) * '\x02' + 0x7f;
        }
        if (bVar2 < 0x80) {
          *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 2;
        }
        else {
          *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 1;
        }
      }
    }
    if ((((*(char *)(iVar1 + 0x1a) == '\0') && ((*(byte *)(iVar1 + 0x16) & 8) == 0)) &&
        (iVar4 = (int)*(char *)(iVar1 + 0x2c) >> 0x1f,
        (char)((int)(((int)*(char *)(iVar1 + 0x2c) + iVar4 * -4) - (uint)(iVar4 << 1 < 0)) >> 2) <
        *(char *)(iVar1 + 0x2b))) && ((*(ushort *)(*(int *)(*param_2 + 0x3f) + 0x29) & 0x10) == 0))
    {
      if (((0x18 < *(ushort *)(*(int *)(*param_2 + 0x3f) + 0x47)) &&
          (0xc < *(ushort *)((int)param_2 + 5))) &&
         (uVar3 = FUN_00050b70((int)param_1,0), '\x01' < (char)uVar3)) {
        return;
      }
      *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 0x18;
    }
  }
  return;
}

/* ---- FUN_00050df0 @ 0x00050df0  size=57 ---- */
void FUN_00050df0(int param_1)

{
  byte bVar1;
  
  bVar1 = entity_get_color(param_1);
  if (bVar1 < 0x1c) {
    *(ushort *)(param_1 + 0x20) = (ushort)*(byte *)(param_1 + 0x25);
    entity_set_color(param_1,bVar1 + 2);
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) & 0xcf | 0x20;
  }
  return;
}

/* ---- FUN_00050e30 @ 0x00050e30  size=457 ---- */
void FUN_00050e30(int param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  
  if (((*(char *)(*(int *)(param_1 + 0x3f) + 0x2b) == '\0') &&
      (iVar2 = *(int *)(*(int *)(param_1 + 0x3f) + 0x12), *(short *)(iVar2 + 0x20) == 1)) &&
     ((*(ushort *)(iVar2 + 0x1c) & 0x440) == 0x440)) {
    *(undefined2 *)(param_1 + 0x20) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
  }
  if (*(char *)(param_1 + 0x25) != '\0') {
    *(char *)(param_1 + 0x25) = *(char *)(param_1 + 0x25) + -1;
  }
  iVar2 = melee_object_first();
  do {
    if (iVar2 == 0) {
LAB_00050fac:
      if ((iVar2 == 0) && (*(short *)(param_1 + 0x20) != 0)) {
        *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 0xbf9f | 0x4020;
        entity_set_class(param_1,4);
        *(undefined1 *)(param_1 + 0x25) = 0;
        *(undefined1 *)(param_1 + 0x23) = 0;
        uVar3 = melee_rand('\0');
        *(code **)(param_1 + 0xc) = FUN_00051000;
        *(char *)(param_1 + 0x1e) = (char)uVar3;
      }
      return;
    }
    if (((*(ushort *)(iVar2 + 0x1c) & 4) != 0) &&
       ((*(ushort *)(iVar2 + 0x1c) & 3) != (*(ushort *)(param_1 + 0x1c) & 3))) {
      if (*(char *)(param_1 + 0x25) == '\f') {
        *(undefined1 *)(param_1 + 0x25) = 0xb;
      }
      *(undefined4 *)(param_1 + 0x37) = *(undefined4 *)(iVar2 + 0x37);
      *(undefined4 *)(param_1 + 0x3b) = *(undefined4 *)(iVar2 + 0x3b);
      if ((*(char *)(*(int *)(iVar2 + 0x3f) + 0x2b) == '\0') || (*(short *)(param_1 + 0x20) == 0)) {
        melee_queue_ship_remove((uint)*(ushort *)(iVar2 + 0x1c),0x87);
        iVar2 = 0;
      }
      else if (*(char *)(param_1 + 0x25) == '\0') {
        *(undefined1 *)(param_1 + 0x25) = 0xc;
        uVar3 = melee_rand('\0');
        if ((uVar3 & 0xff) < 0x10) {
          *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
          *(undefined2 *)(param_1 + 0x20) = 0;
          play_sfx(0xea7,1);
          melee_queue_ship_remove((uint)*(ushort *)(iVar2 + 0x1c),0x87);
        }
        else if ((uVar3 & 0xff) < 0x90) {
          cVar1 = ship_add_crew(*(int *)(iVar2 + 0x3f),-1);
          if (cVar1 == '\0') {
            *(undefined2 *)(iVar2 + 0x20) = 0;
          }
          *(char *)(param_1 + 0x25) = *(char *)(param_1 + 0x25) + '\x01';
          play_sfx(0xea6,1);
        }
      }
      goto LAB_00050fac;
    }
    if (iVar2 == 0) {
      iVar2 = 0;
    }
    else {
      iVar2 = *(int *)(iVar2 + 8);
    }
  } while( true );
}

/* ---- FUN_00051000 @ 0x00051000  size=1168 ---- */
void FUN_00051000(int param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  char cVar4;
  byte bVar5;
  short sVar6;
  ushort uVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  undefined2 extraout_var;
  undefined4 *puVar11;
  int iVar12;
  ushort uVar13;
  int iVar14;
  int iVar15;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined1 uStack_38;
  uint local_34;
  uint local_30;
  int local_2c;
  int local_28;
  uint local_24;
  char local_20;
  char local_1c;
  
  if (((*(char *)(*(int *)(param_1 + 0x3f) + 0x2b) == '\0') &&
      (iVar8 = *(int *)(*(int *)(param_1 + 0x3f) + 0x12), *(short *)(iVar8 + 0x20) == 1)) &&
     ((*(ushort *)(iVar8 + 0x1c) & 0x440) == 0x440)) {
    *(undefined2 *)(param_1 + 0x20) = 0;
    *(undefined1 *)(param_1 + 0x23) = 1;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x50;
  }
  if ((*(byte *)(param_1 + 0x23) & 0xf) == 0) {
    *(byte *)(param_1 + 0x25) = *(byte *)(param_1 + 0x25) & 0xfb;
    iVar8 = melee_object_first();
    iVar15 = 0;
joined_r0x00051072:
    iVar14 = iVar8;
    if (iVar14 != 0) {
      if (iVar14 == 0) {
        iVar8 = 0;
      }
      else {
        iVar8 = *(int *)(iVar14 + 8);
      }
      if (100 < *(byte *)(iVar14 + 0x22)) {
        local_30 = *(int *)(iVar14 + 0x2f) - *(int *)(param_1 + 0x2f);
        local_30 = coord_delta_wrap_x(local_30);
        local_34 = *(int *)(iVar14 + 0x33) - *(int *)(param_1 + 0x33);
        local_34 = coord_delta_wrap_y(local_34);
        iVar12 = (int)(((local_30 ^ (int)local_30 >> 0x1f) - ((int)local_30 >> 0x1f)) + 0x8000) >>
                 0x10;
        iVar9 = (int)(((local_34 ^ (int)local_34 >> 0x1f) - ((int)local_34 >> 0x1f)) + 0x8000) >>
                0x10;
        if ((uint)(iVar12 * iVar12 + iVar9 * iVar9) < 0x27101) {
          uVar10 = vec_angle_from_xy(local_34,local_30);
          local_1c = (char)uVar10;
          if ((byte)((local_1c - *(char *)(param_1 + 0x26)) + 0x20U) < 0x41) {
            iVar8 = 0;
            iVar15 = iVar14;
          }
          *(byte *)(param_1 + 0x25) = *(byte *)(param_1 + 0x25) | 4;
        }
        goto joined_r0x00051072;
      }
      if (((*(ushort *)(iVar14 + 0x1c) & 4) == 0) ||
         (*(char *)(*(int *)(iVar14 + 0x3f) + 0x2b) == '\0')) goto joined_r0x00051072;
      if ((*(ushort *)(iVar14 + 0x1c) & 3) == (*(ushort *)(param_1 + 0x1c) & 3)) {
        if (iVar15 != 0) goto joined_r0x00051072;
      }
      else if ((*(ushort *)(param_1 + 0x1c) >> 8 & 1) == 0) goto joined_r0x00051072;
      iVar15 = iVar14;
      goto joined_r0x00051072;
    }
    local_20 = *(char *)(param_1 + 0x1e);
    if (iVar15 == 0) {
      uVar13 = 0xffff;
    }
    else {
      melee_draw_world_line
                (*(int *)(iVar15 + 0x2f),*(int *)(iVar15 + 0x33),*(int *)(param_1 + 0x2f),
                 *(int *)(param_1 + 0x33),0xf);
      local_30 = *(int *)(iVar15 + 0x2f) - *(int *)(param_1 + 0x2f);
      local_30 = coord_delta_wrap_x(local_30);
      local_34 = *(int *)(iVar15 + 0x33) - *(int *)(param_1 + 0x33);
      local_34 = coord_delta_wrap_y(local_34);
      iVar14 = (int)(((local_30 ^ (int)local_30 >> 0x1f) - ((int)local_30 >> 0x1f)) + 0x8000) >>
               0x10;
      iVar8 = (int)(((local_34 ^ (int)local_34 >> 0x1f) - ((int)local_34 >> 0x1f)) + 0x8000) >> 0x10
      ;
      local_28 = iVar15;
      if (*(byte *)(iVar15 + 0x22) < 0x65) {
        if (((*(ushort *)(iVar15 + 0x1c) & 3) == (*(ushort *)(param_1 + 0x1c) & 3)) &&
           ((*(ushort *)(param_1 + 0x1c) >> 8 & 1) != 0)) {
          entity_next_frame(param_1);
          *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 0xfedf;
          *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
        }
        uVar10 = isqrt32(iVar8 * iVar8 + iVar14 * iVar14);
        sVar6 = (short)(uVar10 >> 6);
        if (sVar6 == 0) {
          sVar6 = 1;
        }
        uStack_40 = *(undefined4 *)(local_28 + 0x26);
        uStack_3c = *(undefined4 *)(local_28 + 0x2a);
        uStack_38 = *(undefined1 *)(local_28 + 0x2e);
        vec_get_scaled((int)&uStack_40,(int *)&local_30,(int *)&local_34,sVar6);
        local_30 = coord_delta_wrap_x((*(int *)(local_28 + 0x2f) + local_30) -
                                      *(int *)(param_1 + 0x2f));
        cVar4 = local_20;
        local_34 = coord_delta_wrap_y((*(int *)(local_28 + 0x33) + local_34) -
                                      *(int *)(param_1 + 0x33));
        uVar10 = vec_angle_from_xy(local_34,local_30);
        bVar5 = (char)uVar10 - cVar4;
        uVar13 = (ushort)bVar5;
        if (bVar5 != 0) {
          if (bVar5 < 0x80) {
            local_20 = cVar4 + '\x10';
          }
          else {
            local_20 = cVar4 + -0x10;
          }
        }
      }
      else {
        bVar5 = (local_1c - local_20) + 0x20;
        uVar13 = (ushort)bVar5;
        if (bVar5 < 0x41) {
          if (bVar5 < 0x20) {
            local_20 = local_20 + '\x10';
          }
          else {
            local_20 = local_20 + -0x10;
          }
        }
        else {
          uVar13 = 0;
        }
      }
    }
    *(char *)(param_1 + 0x1e) = local_20;
    if ((((short)uVar13 < 0x10) || (0xf0 < (short)uVar13)) ||
       (((*(byte *)(param_1 + 0x25) & 1) != 0 && ((*(byte *)(param_1 + 0x25) & 4) == 0)))) {
      iVar8 = *(int *)(param_1 + 0x3f);
      uVar1 = *(undefined1 *)(iVar8 + 0x1e);
      uVar3 = *(undefined2 *)(iVar8 + 0x17);
      uVar2 = *(undefined1 *)(iVar8 + 0x1d);
      bVar5 = *(byte *)(param_1 + 0x25);
      *(undefined1 *)(iVar8 + 0x1e) = 8;
      *(ushort *)(iVar8 + 0x17) = (ushort)bVar5 << 6;
      *(undefined1 *)(iVar8 + 0x1d) = 0x20;
      local_2c = iVar8;
      uVar7 = ship_apply_thrust(param_1);
      local_24 = CONCAT22(extraout_var,uVar7);
      *(undefined2 *)(iVar8 + 0x17) = uVar3;
      *(undefined1 *)(iVar8 + 0x1e) = uVar1;
      *(undefined1 *)(iVar8 + 0x1d) = uVar2;
      if ((((*(byte *)(param_1 + 0x25) & 4) != 0) || (uVar13 != 0)) || ((uVar7 & 0xc0) == 0)) {
        puVar11 = melee_object_new("ORZ MARINE ION");
        iVar8 = melee_object_first();
        melee_object_insert_before((int)puVar11,iVar8);
        *(undefined2 *)(puVar11 + 7) = 0x448;
        *(undefined2 *)(puVar11 + 8) = 1;
        *(undefined1 *)((int)puVar11 + 0x25) = 1;
        entity_set_class((int)puVar11,1);
        cVar4 = local_20;
        entity_set_color((int)puVar11,0x12);
        *(undefined4 *)((int)puVar11 + 0x2f) = *(undefined4 *)(param_1 + 0x2f);
        *(undefined4 *)((int)puVar11 + 0x33) = *(undefined4 *)(param_1 + 0x33);
        *(int *)((int)puVar11 + 0x2f) =
             *(int *)((int)puVar11 + 0x2f) +
             ((uint)((longlong)
                     *(int *)(&DAT_000c2220 + ((ushort)((byte)(cVar4 + 0x80U) + 0x40) & 0xff) * 4) *
                    0x80000) >> 0x10 |
             (int)((ulonglong)
                   ((longlong)
                    *(int *)(&DAT_000c2220 + ((ushort)((byte)(cVar4 + 0x80U) + 0x40) & 0xff) * 4) *
                   0x80000) >> 0x20) << 0x10);
        iVar8 = *(int *)(&DAT_000c2220 + (uint)(byte)(cVar4 + 0x80U) * 4);
        puVar11[6] = FUN_00050df0;
        *(uint *)((int)puVar11 + 0x33) =
             *(int *)((int)puVar11 + 0x33) +
             ((uint)((longlong)iVar8 * 0x80000) >> 0x10 |
             (int)((ulonglong)((longlong)iVar8 * 0x80000) >> 0x20) << 0x10);
        *(int *)((int)puVar11 + 0x3f) = local_2c;
        *(undefined4 *)((int)puVar11 + 0x37) = *(undefined4 *)((int)puVar11 + 0x2f);
        *(undefined4 *)((int)puVar11 + 0x3b) = *(undefined4 *)((int)puVar11 + 0x33);
        *(short *)(puVar11 + 8) = *(short *)(puVar11 + 8) + -1;
        *(byte *)((int)puVar11 + 0x1d) = *(byte *)((int)puVar11 + 0x1d) | 8;
      }
      *(char *)(param_1 + 0x25) = (char)((int)(local_24 & 0xffff) >> 6);
    }
  }
  else {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
  }
  return;
}

/* ---- FUN_00051490 @ 0x00051490  size=403 ---- */
void FUN_00051490(int param_1,int param_2)

{
  char cVar1;
  uint uVar2;
  
  if (((*(short *)(param_1 + 0x20) != 0) && ((*(ushort *)(param_1 + 0x1c) & 0xc0) == 0)) &&
     ((*(ushort *)(param_2 + 0x1c) >> 8 & 4) == 0)) {
    if ((*(ushort *)(param_1 + 0x1c) & 3) != (*(ushort *)(param_2 + 0x1c) & 3)) {
      *(undefined1 *)(param_1 + 0x23) = 5;
      *(byte *)(param_1 + 0x25) = *(byte *)(param_1 + 0x25) & 0xfc;
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x80;
    }
    if (*(byte *)(param_2 + 0x22) < 0x65) {
      if (((*(ushort *)(param_2 + 0x1c) & 4) != 0) &&
         (((*(ushort *)(param_2 + 0x1c) >> 8 & 4) != 0 || (*(short *)(param_2 + 0x20) == 1)))) {
        *(byte *)(param_2 + 0x1c) = *(byte *)(param_2 + 0x1c) & 0x7f;
        if ((*(ushort *)(param_1 + 0x1c) & 0x80) == 0) {
          ship_add_crew(*(int *)(param_2 + 0x3f),'\x01');
          *(undefined1 *)(param_1 + 0x1f) = 0;
          *(undefined2 *)(param_1 + 0x20) = 0;
          *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) | 0x450;
        }
        else if (((*(ushort *)(param_1 + 0x1c) >> 8 & 1) != 0) &&
                (*(char *)(*(int *)(param_2 + 0x3f) + 0x2b) != '\0')) {
          cVar1 = ship_add_crew(*(int *)(param_2 + 0x3f),-1);
          if (cVar1 == '\0') {
            *(undefined2 *)(param_2 + 0x20) = 0;
          }
          else {
            uVar2 = FUN_00050b70(param_1,1);
            *(undefined1 *)(param_1 + 0x25) = 0xc;
            *(char *)(param_1 + 0x23) = (char)uVar2;
            *(byte *)(param_1 + 0x1d) = *(byte *)(param_1 + 0x1d) & 0xbf;
            *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x40;
            entity_set_class(param_1,0);
            *(code **)(param_1 + 0xc) = FUN_00050e30;
          }
          play_sfx(0xea3,1);
          melee_queue_ship_push((uint)*(ushort *)(param_2 + 0x1c),0x87);
        }
        *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) & 0x7f;
      }
    }
    else {
      *(undefined1 *)(param_1 + 0x1f) = 0;
      *(undefined2 *)(param_1 + 0x20) = 0;
      *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) | 0x440;
    }
  }
  return;
}

/* ---- FUN_00051630 @ 0x00051630  size=41 ---- */
void FUN_00051630(int param_1)

{
  if (*(char *)(param_1 + 0x23) != '\0') {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
    return;
  }
  entity_next_frame(param_1);
  *(undefined1 *)(param_1 + 0x23) = *(undefined1 *)(param_1 + 0x25);
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  return;
}
