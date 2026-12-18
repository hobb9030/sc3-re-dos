/* ==================================================================
 * src_reconstructed/game/misc/batch_051660_052be0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00051660@00051660, FUN_00051b10@00051b10, FUN_00051be0@00051be0, FUN_00051bf0@00051bf0, FUN_00051c30@00051c30, FUN_00051ce0@00051ce0, FUN_00051d80@00051d80, FUN_00051f70@00051f70, FUN_00051f80@00051f80, FUN_000521d0@000521d0, FUN_00052300@00052300, FUN_00052340@00052340, FUN_000523e0@000523e0, FUN_000524b0@000524b0, FUN_00052510@00052510, FUN_00052520@00052520, FUN_00052560@00052560, FUN_00052590@00052590, FUN_00052690@00052690, FUN_000526f0@000526f0, FUN_00052820@00052820, FUN_00052880@00052880, FUN_000528c0@000528c0, FUN_00052a90@00052a90, FUN_00052be0@00052be0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00051660 @ 0x00051660  size=1187 ---- */
void FUN_00051660(int param_1)

{
  int iVar1;
  int iVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 *puVar8;
  uint uVar9;
  ushort uVar10;
  byte local_1c [4];
  
  if (*(short *)(param_1 + 0x20) == 0) {
    entity_set_class(param_1,0);
    iVar1 = *(int *)(param_1 + 0x3f);
    iVar2 = *(int *)(iVar1 + 0x12);
    if (iVar2 != 0) {
      puVar6 = melee_object_new("ORZ TURRET");
      *(ushort *)(puVar6 + 7) = *(ushort *)(param_1 + 0x1c) & 3 | 0x1d60;
      *(undefined2 *)(puVar6 + 8) = 1;
      puVar6[0x13] = *(undefined4 *)(param_1 + 0x4c);
      *(undefined4 *)((int)puVar6 + 0x2f) = *(undefined4 *)(iVar2 + 0x37);
      *(undefined4 *)((int)puVar6 + 0x33) = *(undefined4 *)(iVar2 + 0x3b);
      *(undefined1 *)((int)puVar6 + 0x23) = *(undefined1 *)(param_1 + 0x23);
      *(undefined1 *)((int)puVar6 + 0x25) = *(undefined1 *)(param_1 + 0x25);
      if (*(char *)((int)puVar6 + 0x23) == '\0') {
        if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && ((*(ushort *)(iVar1 + 0x17) & 3) != 0)) {
          if ((*(ushort *)(iVar1 + 0x17) & 2) == 0) {
            *(char *)((int)puVar6 + 0x25) = *(char *)((int)puVar6 + 0x25) + -0x10;
          }
          else {
            *(char *)((int)puVar6 + 0x25) = *(char *)((int)puVar6 + 0x25) + '\x10';
          }
          *(undefined1 *)((int)puVar6 + 0x23) = 3;
          play_sfx(0xe9e,1);
        }
      }
      else {
        *(char *)((int)puVar6 + 0x23) = *(char *)((int)puVar6 + 0x23) + -1;
      }
      local_1c[0] = *(char *)(iVar2 + 0x1e) + *(char *)((int)puVar6 + 0x25);
      uVar10 = *(ushort *)(iVar1 + 0x29) & 0xf87f;
      *(ushort *)(iVar1 + 0x29) = uVar10;
      *(ushort *)(iVar1 + 0x29) =
           uVar10 | (ushort)(0x80 << (sbyte)((int)(uint)(byte)(*(char *)((int)puVar6 + 0x25) + 0x20)
                                            >> 6));
      *(byte *)((int)puVar6 + 0x1e) = local_1c[0];
      if ((*(ushort *)(iVar1 + 0x17) & 8) != 0) {
        iVar7 = melee_object_last();
        if (((iVar7 != param_1) &&
            ((*(ushort *)(iVar7 + 0x1c) & 3) == (*(ushort *)(param_1 + 0x1c) & 3))) &&
           ((*(ushort *)(iVar7 + 0x1c) & 8) != 0)) {
          cVar3 = entity_get_class(iVar7);
          if (cVar3 == '\x04') {
            puVar8 = melee_object_new("ORZ MUZZLE FLASH");
            *(uint *)((int)puVar6 + 0x2f) =
                 *(int *)((int)puVar6 + 0x2f) -
                 ((uint)((longlong)
                         *(int *)(&DAT_000c2220 + ((ushort)(local_1c[0] + 0x40) & 0xff) * 4) *
                        0x80000) >> 0x10 |
                 (int)((ulonglong)
                       ((longlong)
                        *(int *)(&DAT_000c2220 + ((ushort)(local_1c[0] + 0x40) & 0xff) * 4) *
                       0x80000) >> 0x20) << 0x10);
            *(uint *)((int)puVar6 + 0x33) =
                 *(int *)((int)puVar6 + 0x33) -
                 ((uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_1c[0] * 4) * 0x80000) >>
                  0x10 | (int)((ulonglong)
                               ((longlong)*(int *)(&DAT_000c2220 + (uint)local_1c[0] * 4) * 0x80000)
                              >> 0x20) << 0x10);
            uVar10 = *(ushort *)(param_1 + 0x1c);
            *(undefined2 *)(puVar8 + 8) = 4;
            *(ushort *)(puVar8 + 7) = uVar10 & 3 | 0x548;
            *(uint *)((int)puVar8 + 0x2f) =
                 *(int *)((int)puVar6 + 0x2f) +
                 ((uint)((longlong)
                         *(int *)(&DAT_000c2220 + ((ushort)(local_1c[0] + 0x40) & 0xff) * 4) *
                        0x980000) >> 0x10 |
                 (int)((ulonglong)
                       ((longlong)
                        *(int *)(&DAT_000c2220 + ((ushort)(local_1c[0] + 0x40) & 0xff) * 4) *
                       0x980000) >> 0x20) << 0x10);
            *(uint *)((int)puVar8 + 0x33) =
                 *(int *)((int)puVar6 + 0x33) +
                 ((uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_1c[0] * 4) * 0x980000) >>
                  0x10 | (int)((ulonglong)
                               ((longlong)*(int *)(&DAT_000c2220 + (uint)local_1c[0] * 4) * 0x980000
                               ) >> 0x20) << 0x10);
            entity_set_sprite_set((int)puVar8,0x40);
            puVar8[3] = FUN_00051630;
            *(int *)((int)puVar8 + 0x3f) = iVar1;
            entity_set_class((int)puVar8,4);
            melee_object_append((int)puVar8);
          }
        }
      }
      *(undefined4 *)((int)puVar6 + 0x37) = *(undefined4 *)((int)puVar6 + 0x2f);
      *(undefined4 *)((int)puVar6 + 0x3b) = *(undefined4 *)((int)puVar6 + 0x33);
      bVar4 = entity_get_class(iVar2);
      entity_set_class((int)puVar6,bVar4);
      uVar5 = entity_get_color(iVar2);
      entity_set_color((int)puVar6,uVar5);
      puVar6[4] = *(undefined4 *)(param_1 + 0x10);
      *(int *)((int)puVar6 + 0x3f) = iVar1;
      melee_object_insert_before((int)puVar6,*(int *)(param_1 + 8));
      if (((*(char *)(iVar1 + 0x1a) == '\0') && ((*(ushort *)(iVar1 + 0x17) & 0x10) != 0)) &&
         (((*(ushort *)(iVar1 + 0x17) & 8) != 0 && ('\x01' < *(char *)(iVar1 + 0x2b))))) {
        if (*(char *)(*(int *)(param_1 + 0x3f) + 0x1c) == '\0') {
          cVar3 = '\b';
        }
        else {
          cVar3 = '\f';
        }
        uVar9 = FUN_00050b70(param_1,0);
        if ((char)uVar9 < cVar3) {
          iVar7 = FUN_00049660(iVar2,(char *)local_1c);
          if (-1 < iVar7) {
            puVar6 = melee_object_new("ORZ MARINE");
            uVar10 = *(ushort *)(param_1 + 0x1c);
            *(undefined2 *)(puVar6 + 8) = 1;
            *(undefined1 *)((int)puVar6 + 0x1f) = 3;
            *(ushort *)(puVar6 + 7) = uVar10 & 3 | 0x4108;
            *(undefined1 *)((int)puVar6 + 0x22) = 1;
            local_1c[0] = *(byte *)(iVar2 + 0x1e);
            *(uint *)((int)puVar6 + 0x2f) =
                 *(int *)(iVar2 + 0x2f) -
                 ((uint)((longlong)
                         *(int *)(&DAT_000c2220 + ((ushort)(local_1c[0] + 0x40) & 0xff) * 4) *
                        0x980000) >> 0x10 |
                 (int)((ulonglong)
                       ((longlong)
                        *(int *)(&DAT_000c2220 + ((ushort)(local_1c[0] + 0x40) & 0xff) * 4) *
                       0x980000) >> 0x20) << 0x10);
            *(uint *)((int)puVar6 + 0x33) =
                 *(int *)(iVar2 + 0x33) -
                 ((uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_1c[0] * 4) * 0x980000) >>
                  0x10 | (int)((ulonglong)
                               ((longlong)*(int *)(&DAT_000c2220 + (uint)local_1c[0] * 4) * 0x980000
                               ) >> 0x20) << 0x10);
            entity_set_sprite_set((int)puVar6,0x3d);
            *(undefined1 *)((int)puVar6 + 0x23) = 0;
            puVar6[3] = FUN_00051000;
            puVar6[5] = FUN_00051490;
            *(byte *)((int)puVar6 + 0x1e) = local_1c[0] + 0x80;
            *(int *)((int)puVar6 + 0x3f) = iVar1;
            entity_set_class((int)puVar6,4);
            melee_object_append((int)puVar6);
            ship_add_crew(iVar1,-1);
            play_sfx(0xea0,1);
            *(undefined1 *)(iVar1 + 0x1a) = *(undefined1 *)(iVar1 + 0x27);
          }
        }
      }
    }
  }
  return;
}

/* ---- FUN_00051b10 @ 0x00051b10  size=205 ---- */
void FUN_00051b10(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 *puVar3;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  if ((*(ushort *)(param_1 + 0x1c) & 8) == 0) {
    if ((((*(ushort *)(iVar2 + 0x17) & 0x10) != 0) && ((*(ushort *)(iVar2 + 0x17) & 3) != 0)) &&
       (*(char *)(param_1 + 0x23) == '\0')) {
      *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + '\x01';
    }
    if ((((*(ushort *)(iVar2 + 0x17) & 0x10) != 0) && ((*(ushort *)(iVar2 + 0x17) & 8) != 0)) &&
       (*(char *)(iVar2 + 0x19) == '\0')) {
      *(undefined1 *)(iVar2 + 0x19) = 1;
    }
  }
  else {
    puVar3 = melee_object_new("ORZ TURRET");
    *(ushort *)(puVar3 + 7) = *(ushort *)(param_1 + 0x1c) & 3 | 0x540;
    *(undefined2 *)(puVar3 + 8) = 1;
    entity_set_sprite_set((int)puVar3,0x3f);
    uVar1 = *(undefined1 *)(param_1 + 0x1e);
    *(undefined1 *)((int)puVar3 + 0x25) = 0;
    puVar3[4] = FUN_00051660;
    *(undefined1 *)((int)puVar3 + 0x1e) = uVar1;
    *(int *)((int)puVar3 + 0x3f) = iVar2;
    melee_object_insert_before((int)puVar3,*(int *)(param_1 + 8));
  }
  return;
}

/* ---- FUN_00051be0 @ 0x00051be0  size=16 ---- */
undefined4 FUN_00051be0(char param_1)

{
  if (param_1 != '\0') {
    return 0x18;
  }
  return 0x10;
}

/* ---- FUN_00051bf0 @ 0x00051bf0  size=36 ---- */
void FUN_00051bf0(int param_1)

{
  undefined4 uVar1;
  
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x28) = 5;
  uVar1 = FUN_00051be0('\x01');
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2b) = (char)uVar1;
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2c) = (char)uVar1;
  return;
}

/* ---- FUN_00051c30 @ 0x00051c30  size=163 ---- */
undefined4 FUN_00051c30(int param_1,int *param_2)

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
  local_22 = 2;
  local_20 = 4;
  local_26 = 0xa0;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x8100;
  local_1b = FUN_00051f80;
  local_1d = 0x3c;
  local_17 = 1;
  local_15 = 0x42;
  local_14 = 0;
  puVar2 = weapon_spawn_missile(&local_30);
  *param_2 = (int)puVar2;
  *puVar2 = "Owa Missile";
  *(undefined1 *)(*param_2 + 0x23) = 2;
  iVar1 = *param_2;
  *(undefined1 *)(iVar1 + 0x24) = 4;
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

/* ---- FUN_00051ce0 @ 0x00051ce0  size=147 ---- */
void FUN_00051ce0(int param_1)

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
  local_2a = 0x50;
  local_2c = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_1f = 0;
  local_21 = 10;
  local_19 = 0x44;
  local_18 = 0;
  puVar2 = weapon_spawn_missile(&local_34);
  puVar2[5] = FUN_000523e0;
  *(undefined4 *)((int)puVar2 + 0x3f) = uVar1;
  return;
}

/* ---- FUN_00051d80 @ 0x00051d80  size=136 ---- */
int * FUN_00051d80(undefined4 *param_1,int *param_2,int param_3)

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
  if ((*piVar3 == 0) || (*(char *)((int)param_2 + 0x17) != '\x02')) goto LAB_00051df3;
  iVar5 = *piVar3;
  if ((*(ushort *)(iVar5 + 0x1c) & 0x400) != 0) {
    if ((*(char *)(iVar5 + 0x22) == '\0') && ((*(ushort *)(iVar5 + 0x1c) >> 8 & 0x40) == 0))
    goto LAB_00051df3;
    uVar1 = *(ushort *)((int)param_2 + 0x15);
    *(ushort *)((int)param_2 + 0x15) = uVar1 >> 1;
    if (uVar1 >> 1 == 0) {
      *(undefined2 *)((int)param_2 + 0x15) = 1;
    }
    if (*(char *)(*piVar3 + 0x22) != '\0') {
      *piVar3 = 0;
      goto LAB_00051df3;
    }
  }
  *(undefined1 *)((int)param_2 + 0x17) = 0;
LAB_00051df3:
  if (*param_2 != 0) {
    *(undefined1 *)((int)param_2 + 7) = 2;
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  piVar3 = piVar2;
  if ((*(char *)((int)piVar2 + 0x1a) == '\0') &&
     (*(byte *)((int)piVar2 + 0x16) = *(byte *)((int)piVar2 + 0x16) & 0xef, piVar3 = param_2,
     *param_2 != 0)) {
    piVar3 = (int *)melee_object_first();
    while ((piVar3 != (int *)0x0 &&
           ((((*(int *)((int)piVar3 + 0x43) != *param_2 || ((*(ushort *)(piVar3 + 7) & 0x40) == 0))
             || ((*(ushort *)(piVar3 + 7) & 3) != (*(ushort *)(param_1 + 7) & 3))) ||
            (*(ushort *)(piVar3 + 8) < 5))))) {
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
      puVar4 = (undefined4 *)FUN_00051ce0((int)auStack_70);
      piVar3 = (int *)0x0;
      if (puVar4 != (undefined4 *)0x0) {
        if ((*(ushort *)(puVar4 + 7) & 8) != 0) {
          *(undefined4 *)((int)puVar4 + 0x37) = *(undefined4 *)((int)puVar4 + 0x2f);
          *(undefined4 *)((int)puVar4 + 0x3b) = *(undefined4 *)((int)puVar4 + 0x33);
        }
        _DAT_000c21f0 = 4;
        _DAT_000c21f4 = 0xf;
        iVar5 = FUN_000480a0(puVar4,(undefined4 *)*param_2,*(byte *)(puVar4 + 8),
                             *(short *)(&DAT_000c33ec +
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

/* ---- FUN_00051f70 @ 0x00051f70  size=1 ---- */
void FUN_00051f70(void)

{
  return;
}

/* ---- FUN_00051f80 @ 0x00051f80  size=585 ---- */
void FUN_00051f80(int param_1)

{
  char cVar1;
  ushort uVar2;
  longlong lVar3;
  longlong lVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined4 *puVar8;
  ushort uVar9;
  int iVar10;
  int iVar11;
  char local_20;
  byte local_1c [4];
  
  local_1c[0] = *(byte *)(param_1 + 0x1e);
  if (*(char *)(param_1 + 0x23) == '\0') {
    iVar11 = FUN_00049660(param_1,(char *)local_1c);
    if (0 < iVar11) {
      *(byte *)(param_1 + 0x1e) = local_1c[0];
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
    }
    *(undefined1 *)(param_1 + 0x23) = 2;
  }
  else {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
  }
  vec_set_polar((byte *)(param_1 + 0x26),0x500000,local_1c[0]);
  if (*(int *)(param_1 + 0x43) != 0) {
    uVar5 = coord_delta_wrap_x(*(int *)(*(int *)(param_1 + 0x43) + 0x37) - *(int *)(param_1 + 0x37))
    ;
    uVar6 = coord_delta_wrap_y(*(int *)(*(int *)(param_1 + 0x43) + 0x3b) - *(int *)(param_1 + 0x3b))
    ;
    iVar10 = (int)((uVar5 ^ (int)uVar5 >> 0x1f) - ((int)uVar5 >> 0x1f)) >> 0x10;
    iVar7 = (int)((uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f)) >> 0x10;
    uVar5 = vec_angle_from_xy(uVar6,uVar5);
    local_1c[0] = -(char)uVar5;
    lVar3 = (longlong)*(int *)(*(int *)(param_1 + 0x43) + 0x27) *
            (longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1c[0] + 0x40) & 0xff) * 4);
    uVar5 = (uint)lVar3;
    lVar4 = (longlong)*(int *)(*(int *)(param_1 + 0x43) + 0x2b) *
            (longlong)*(int *)(&DAT_000c2220 + (uint)local_1c[0] * 4);
    uVar6 = (uint)lVar4;
    uVar5 = ((uVar5 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10) +
            (uint)((uVar5 >> 0xf & 1) != 0)) -
            ((uVar6 >> 0x10 | (int)((ulonglong)lVar4 >> 0x20) << 0x10) +
            (uint)((uVar6 >> 0xf & 1) != 0));
    iVar11 = ((int)((uVar5 ^ (int)uVar5 >> 0x1f) - ((int)uVar5 >> 0x1f)) >> 0x10) * 0xf;
    iVar11 = iVar11 * iVar11;
    if ((int)uVar5 < 0) {
      iVar11 = -iVar11;
    }
    if ((uint)(iVar10 * iVar10 + iVar7 * iVar7 + iVar11) < 0x2bf200) {
      *(undefined2 *)(param_1 + 0x20) = 1;
    }
  }
  if (*(short *)(param_1 + 0x20) == 1) {
    local_20 = '\0';
    for (uVar9 = 0; uVar9 < 8; uVar9 = uVar9 + 1) {
      puVar8 = melee_object_new("Owa Warhead");
      *(undefined1 *)((int)puVar8 + 0x1f) = 1;
      *(undefined1 *)((int)puVar8 + 0x22) = 1;
      uVar2 = *(ushort *)(param_1 + 0x1c);
      *(undefined2 *)(puVar8 + 8) = 0xf;
      *(ushort *)(puVar8 + 7) = uVar2 & 3 | 0x8508;
      cVar1 = *(char *)(param_1 + 0x1e);
      *(undefined1 *)((int)puVar8 + 0x23) = 4;
      puVar8[3] = FUN_000521d0;
      puVar8[5] = projectile_impact;
      *(undefined1 *)((int)puVar8 + 0x25) = 1;
      *(undefined1 *)((int)puVar8 + 0x47) = 7;
      *(char *)((int)puVar8 + 0x1e) = cVar1 + local_20 + -0x20;
      *(undefined4 *)((int)puVar8 + 0x3f) = *(undefined4 *)(param_1 + 0x3f);
      *(undefined4 *)((int)puVar8 + 0x43) = *(undefined4 *)(param_1 + 0x43);
      vec_set_polar((byte *)((int)puVar8 + 0x26),(uint)*(byte *)((int)puVar8 + 0x1e),0);
      *(int *)((int)puVar8 + 0x2f) = *(int *)(param_1 + 0x37) + *(int *)((int)puVar8 + 0x27);
      *(int *)((int)puVar8 + 0x33) = *(int *)(param_1 + 0x3b) + *(int *)((int)puVar8 + 0x2b);
      entity_set_sprite_set((int)puVar8,0x43);
      entity_set_class((int)puVar8,4);
      local_20 = local_20 + '\b';
      melee_object_append((int)puVar8);
    }
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
    *(undefined2 *)(param_1 + 0x20) = 0;
    play_sfx(0xea9,1);
  }
  return;
}

/* ---- FUN_000521d0 @ 0x000521d0  size=302 ---- */
void FUN_000521d0(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  byte local_1c [4];
  
  uVar1 = *(undefined4 *)(param_1 + 0x3f);
  local_1c[0] = *(byte *)(param_1 + 0x1e);
  if (*(char *)(param_1 + 0x23) == '\0') {
    iVar3 = FUN_00049660(param_1,(char *)local_1c);
    if (0 < iVar3) {
      *(byte *)(param_1 + 0x1e) = local_1c[0];
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
    }
    *(undefined1 *)(param_1 + 0x23) = 0;
  }
  else {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
  }
  vec_set_polar((byte *)(param_1 + 0x26),0xa00000,local_1c[0]);
  puVar2 = melee_object_new("Owa Warhead Ion");
  local_1c[0] = *(char *)(param_1 + 0x1e) + 0x80;
  iVar3 = melee_object_first();
  melee_object_insert_before((int)puVar2,iVar3);
  *(undefined2 *)(puVar2 + 7) = 0x448;
  *(undefined2 *)(puVar2 + 8) = 1;
  *(undefined1 *)((int)puVar2 + 0x25) = 1;
  entity_set_class((int)puVar2,1);
  entity_set_color((int)puVar2,0x12);
  *(undefined4 *)((int)puVar2 + 0x2f) = *(undefined4 *)(param_1 + 0x2f);
  *(undefined4 *)((int)puVar2 + 0x33) = *(undefined4 *)(param_1 + 0x33);
  *(uint *)((int)puVar2 + 0x2f) =
       *(int *)((int)puVar2 + 0x2f) +
       ((uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1c[0] + 0x40) & 0xff) * 4) *
              0x80000) >> 0x10 |
       (int)((ulonglong)
             ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1c[0] + 0x40) & 0xff) * 4) *
             0x80000) >> 0x20) << 0x10);
  iVar3 = *(int *)(&DAT_000c2220 + (uint)local_1c[0] * 4);
  puVar2[6] = FUN_00052300;
  *(uint *)((int)puVar2 + 0x33) =
       *(int *)((int)puVar2 + 0x33) +
       ((uint)((longlong)iVar3 * 0x80000) >> 0x10 |
       (int)((ulonglong)((longlong)iVar3 * 0x80000) >> 0x20) << 0x10);
  *(undefined4 *)((int)puVar2 + 0x3f) = uVar1;
  *(undefined4 *)((int)puVar2 + 0x37) = *(undefined4 *)((int)puVar2 + 0x2f);
  *(undefined4 *)((int)puVar2 + 0x3b) = *(undefined4 *)((int)puVar2 + 0x33);
  *(short *)(puVar2 + 8) = *(short *)(puVar2 + 8) + -1;
  *(byte *)((int)puVar2 + 0x1d) = *(byte *)((int)puVar2 + 0x1d) | 8;
  return;
}

/* ---- FUN_00052300 @ 0x00052300  size=57 ---- */
void FUN_00052300(int param_1)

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

/* ---- FUN_00052340 @ 0x00052340  size=147 ---- */
void FUN_00052340(int param_1)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + 0x43);
  if (((*(char *)(*(int *)(param_1 + 0x3f) + 0x2b) == '\0') &&
      (iVar3 = *(int *)(*(int *)(param_1 + 0x3f) + 0x12), *(short *)(iVar3 + 0x20) == 1)) &&
     ((*(ushort *)(iVar3 + 0x1c) & 0x440) == 0x440)) {
    *(undefined2 *)(param_1 + 0x20) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
  }
  if ((iVar2 == 0) || (*(int *)(iVar2 + 0x3f) == 0)) {
    *(undefined2 *)(param_1 + 0x20) = 0;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
  }
  else {
    pbVar1 = (byte *)(*(int *)(iVar2 + 0x3f) + 0x16);
    *pbVar1 = *pbVar1 & 0xf8;
    *(undefined4 *)(param_1 + 0x37) = *(undefined4 *)(iVar2 + 0x37);
    *(undefined4 *)(param_1 + 0x3b) = *(undefined4 *)(iVar2 + 0x3b);
    if (*(ushort *)(param_1 + 0x20) < 2) {
      melee_queue_ship_remove((uint)*(ushort *)(iVar2 + 0x1c),0x88);
    }
  }
  return;
}

/* ---- FUN_000523e0 @ 0x000523e0  size=194 ---- */
undefined4 *
FUN_000523e0(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
            undefined4 param_6)

{
  ushort uVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  if ((*(ushort *)(param_2 + 0x1c) & 4) != 0) {
    puVar3 = melee_object_new("Owa Paralysis");
    if (puVar3 != (undefined4 *)0x0) {
      *(undefined1 *)((int)puVar3 + 0x1f) = 0;
      *(undefined2 *)(puVar3 + 8) = 200;
      uVar1 = *(ushort *)(param_1 + 0x1c);
      puVar3[3] = FUN_00052340;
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
    melee_queue_ship_push((uint)*(ushort *)(param_2 + 0x1c),0x88);
    return (undefined4 *)0x0;
  }
  puVar3 = projectile_impact(param_1,param_2,param_5,param_1,param_5,param_6);
  return puVar3;
}

/* ---- FUN_000524b0 @ 0x000524b0  size=89 ---- */
void FUN_000524b0(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-4);
    if (cVar2 != '\0') {
      play_sfx(*(ushort *)(iVar1 + 0x54),1);
      iVar3 = FUN_00051ce0(param_1);
      if (iVar3 != 0) {
        melee_object_append(iVar3);
      }
      *(undefined1 *)(iVar1 + 0x1a) = *(undefined1 *)(iVar1 + 0x27);
    }
  }
  return;
}

/* ---- FUN_00052510 @ 0x00052510  size=16 ---- */
undefined4 FUN_00052510(char param_1)

{
  if (param_1 != '\0') {
    return 0x1e;
  }
  return 0x14;
}

/* ---- FUN_00052520 @ 0x00052520  size=47 ---- */
void FUN_00052520(int param_1)

{
  undefined4 uVar1;
  
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1e) = 5;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x28) = 6;
  uVar1 = FUN_00052510('\x01');
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2b) = (char)uVar1;
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2c) = (char)uVar1;
  return;
}

/* ---- FUN_00052560 @ 0x00052560  size=41 ---- */
void FUN_00052560(int param_1)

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

/* ---- FUN_00052590 @ 0x00052590  size=255 ---- */
undefined4 FUN_00052590(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int local_44;
  undefined4 local_40;
  ushort local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  undefined2 local_36;
  undefined2 local_34;
  char local_32;
  undefined2 local_31;
  undefined4 local_2f;
  undefined2 local_2b;
  undefined1 local_29;
  undefined1 local_28;
  int local_24;
  int local_20;
  int local_1c;
  char local_18;
  
  local_44 = *(int *)(param_1 + 0x37);
  local_40 = *(undefined4 *)(param_1 + 0x3b);
  local_3a = 0x2b;
  local_38 = 0x60;
  local_36 = 1;
  local_34 = 1;
  local_2b = 1;
  local_3c = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_2f = 0;
  local_31 = 5;
  local_1c = 0;
  local_29 = 0x46;
  local_18 = '\0';
  local_28 = 0;
  do {
    local_32 = *(char *)(param_1 + 0x1e) + local_18;
    if (local_1c == 2) {
      local_32 = local_32 + '@';
    }
    puVar1 = weapon_spawn_missile(&local_44);
    *param_2 = puVar1;
    vec_get(param_1 + 0x26,&local_20,&local_24);
    vec_add((undefined1 *)((int)puVar1 + 0x26),local_20,local_24);
    *(int *)((int)puVar1 + 0x2f) = *(int *)((int)puVar1 + 0x2f) - local_20;
    puVar1[3] = FUN_00052560;
    *(int *)((int)puVar1 + 0x33) = *(int *)((int)puVar1 + 0x33) - local_24;
    local_18 = local_18 + '@';
    local_1c = local_1c + 1;
    param_2 = param_2 + 1;
  } while (local_1c < 3);
  return CONCAT31((int3)((uint)local_24 >> 8),3);
}

/* ---- FUN_00052690 @ 0x00052690  size=90 ---- */
void FUN_00052690(undefined4 *param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = *(int *)((int)param_1 + 0x3f);
  if ((DAT_000c3470 != 0) && (*(char *)(iVar1 + 0x1a) != '\0')) {
    melee_object_free(DAT_000c3470);
    DAT_000c3470 = 0;
  }
  if (*(char *)(iVar1 + 0x2d) < *(char *)(iVar1 + 0x2e)) {
    if (*(char *)(iVar1 + 0x1a) != '\0') {
      uVar2 = melee_rand('\0');
      if ('\x13' < (char)uVar2) goto LAB_000526dd;
    }
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 0x10;
  }
  else {
LAB_000526dd:
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) & 0xef;
  }
  FUN_00048c00(param_1,param_2,param_3);
  return;
}

/* ---- FUN_000526f0 @ 0x000526f0  size=299 ---- */
void FUN_000526f0(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((*(ushort *)(param_1 + 0x1c) & 4) == 0) {
    *(code **)(*(int *)(iVar1 + 0x12) + 0x18) = FUN_000526f0;
    return;
  }
  *(undefined1 *)(param_1 + 0x22) = 1;
  *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 3 | 0x10c;
  *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(iVar1 + 0x2f);
  *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(iVar1 + 0x33);
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(iVar1 + 0x37);
  *(code **)(iVar1 + 0x2f) = FUN_00052a90;
  *(code **)(iVar1 + 0x33) = FUN_00052be0;
  *(code **)(iVar1 + 0x37) = FUN_00052590;
  *(undefined1 *)(iVar1 + 0x2b) = 8;
  *(undefined1 *)(iVar1 + 0x2d) = 0xc;
  *(undefined1 *)(iVar1 + 0x1d) = 0x40;
  *(undefined1 *)(iVar1 + 0x1e) = 0x10;
  *(undefined1 *)(iVar1 + 0x23) = 0;
  *(undefined1 *)(iVar1 + 0x25) = 0;
  *(undefined1 *)(iVar1 + 0x27) = 0;
  *(undefined1 *)(iVar1 + 0x16) = 0;
  *(undefined2 *)(iVar1 + 0x17) = 0;
  *(undefined1 *)(iVar1 + 0x1b) = 0;
  *(undefined1 *)(iVar1 + 0x19) = 0;
  *(undefined1 *)(iVar1 + 0x1a) = 0;
  *(undefined1 *)(param_1 + 0x23) = 0;
  *(undefined1 *)(param_1 + 0x25) = 0;
  *(undefined2 *)(param_1 + 0x20) = 1;
  uVar2 = melee_rand('\x01');
  *(char *)(param_1 + 0x1e) = (char)(((int)(uVar2 & 0xff) >> 4) << 4);
  entity_set_class(param_1,4);
  entity_set_sprite_set(param_1,0x45);
  do {
    do {
      uVar2 = melee_rand('\x01');
      iVar3 = coord_wrap_x((int)(short)((ushort)uVar2 & 0x3fff) << 0x10);
      *(int *)(param_1 + 0x2f) = iVar3;
      uVar2 = melee_rand('\x01');
      iVar3 = coord_wrap_y((int)(short)((ushort)uVar2 & 0x3fff) << 0x10);
      *(int *)(param_1 + 0x33) = iVar3;
      uVar4 = FUN_00050550(param_1);
    } while ((char)uVar4 != '\0');
    uVar4 = FUN_00050700(param_1);
  } while ((char)uVar4 != '\0');
  *(undefined4 *)(param_1 + 0x43) = *(undefined4 *)(iVar1 + 0x12);
  return;
}

/* ---- FUN_00052820 @ 0x00052820  size=93 ---- */
void FUN_00052820(int param_1)

{
  int iVar1;
  int iVar2;
  
  *(undefined2 *)(param_1 + 0x20) = 1;
  iVar1 = *(int *)(param_1 + 0x3f);
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) & 0xef;
  if (*(char *)(iVar1 + 0x2b) == '\0') {
    iVar2 = *(int *)(iVar1 + 0x12);
    if (100 < *(byte *)(iVar2 + 0x22) + 1) {
      *(undefined2 *)(param_1 + 0x20) = 0;
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
      return;
    }
    *(undefined1 *)(iVar2 + 0x22) = 0xb;
    *(undefined4 *)(iVar1 + 0x2f) = *(undefined4 *)(iVar2 + 0xc);
    *(undefined4 *)(iVar1 + 0x33) = *(undefined4 *)(iVar2 + 0x10);
    *(undefined4 *)(iVar1 + 0x37) = *(undefined4 *)(iVar2 + 0x18);
    *(code **)(param_1 + 0x18) = FUN_000526f0;
  }
  return;
}

/* ---- FUN_00052880 @ 0x00052880  size=54 ---- */
void FUN_00052880(int param_1)

{
  char cVar1;
  
  cVar1 = entity_get_color(param_1);
  if (cVar1 != '\x1d') {
    *(undefined2 *)(param_1 + 0x20) = 1;
    entity_set_color(param_1,cVar1 + '\x01');
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) & 0xcf | 0x20;
  }
  return;
}

/* ---- FUN_000528c0 @ 0x000528c0  size=449 ---- */
void FUN_000528c0(int param_1)

{
  ushort uVar1;
  int iVar2;
  longlong lVar3;
  undefined4 *puVar4;
  int iVar5;
  byte local_1c;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  uVar1 = *(ushort *)(*(int *)(iVar2 + 0x12) + 0x1c);
  if ((uVar1 & 0x40) == 0) {
    *(uint *)(param_1 + 0xc) = (uVar1 & 0xff) & 0xffffff40;
  }
  else {
    puVar4 = melee_object_new("PKUNK SHADOW");
    melee_object_append((int)puVar4);
    *(undefined2 *)(puVar4 + 7) = 0x448;
    *(undefined2 *)(puVar4 + 8) = 1;
    entity_set_class((int)puVar4,3);
    entity_set_color((int)puVar4,0x13);
    entity_set_sprite_set((int)puVar4,0x45);
    *(undefined1 *)((int)puVar4 + 0x1e) =
         *(undefined1 *)(*(int *)(*(int *)(param_1 + 0x3f) + 0x12) + 0x1e);
    *(undefined4 *)((int)puVar4 + 0x2f) = *(undefined4 *)(param_1 + 0x2f);
    *(undefined4 *)((int)puVar4 + 0x33) = *(undefined4 *)(param_1 + 0x33);
    if ((*(ushort *)(param_1 + 0x1c) & 4) == 0) {
      local_1c = *(byte *)(param_1 + 0x22);
      *(uint *)((int)puVar4 + 0x2f) =
           *(int *)((int)puVar4 + 0x2f) +
           ((uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1c + 0x40) & 0xff) * 4) *
                  0x500000) >> 0x10 |
           (int)((ulonglong)
                 ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1c + 0x40) & 0xff) * 4) *
                 0x500000) >> 0x20) << 0x10);
      *(int *)((int)puVar4 + 0x33) =
           *(int *)((int)puVar4 + 0x33) +
           ((uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_1c * 4) * 0x500000) >> 0x10 |
           (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_1c * 4) * 0x500000) >>
                0x20) << 0x10);
      *(undefined4 *)(param_1 + 0xc) = 0;
    }
    else {
      local_1c = *(byte *)(param_1 + 0x1e);
      lVar3 = (longlong)
              (int)((uint)((longlong)
                           *(int *)(&DAT_000c2220 + ((ushort)(local_1c + 0x40) & 0xff) * 4) *
                          0x500000) >> 0x10 |
                   (int)((ulonglong)
                         ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_1c + 0x40) & 0xff) * 4)
                         * 0x500000) >> 0x20) << 0x10) *
              (longlong)(int)((*(ushort *)(param_1 + 0x20) - 1) * 0x10000);
      *(uint *)((int)puVar4 + 0x2f) =
           *(int *)((int)puVar4 + 0x2f) -
           ((uint)lVar3 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10);
      lVar3 = (longlong)
              (int)((uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_1c * 4) * 0x500000) >>
                    0x10 | (int)((ulonglong)
                                 ((longlong)*(int *)(&DAT_000c2220 + (uint)local_1c * 4) * 0x500000)
                                >> 0x20) << 0x10) *
              (longlong)(int)((*(ushort *)(param_1 + 0x20) - 1) * 0x10000);
      *(uint *)((int)puVar4 + 0x33) =
           *(int *)((int)puVar4 + 0x33) -
           ((uint)lVar3 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10);
      iVar5 = coord_wrap_x(*(int *)((int)puVar4 + 0x2f));
      *(int *)((int)puVar4 + 0x2f) = iVar5;
      iVar5 = coord_wrap_y(*(int *)((int)puVar4 + 0x33));
      *(int *)((int)puVar4 + 0x33) = iVar5;
    }
    puVar4[3] = FUN_000528c0;
    *(byte *)((int)puVar4 + 0x22) = local_1c;
    puVar4[6] = FUN_00052880;
    *(int *)((int)puVar4 + 0x3f) = iVar2;
  }
  return;
}

/* ---- FUN_00052a90 @ 0x00052a90  size=334 ---- */
void FUN_00052a90(int param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  char cVar6;
  undefined4 uVar5;
  short sVar7;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  if ((*(ushort *)(param_1 + 0x1c) & 8) != 0) {
    uVar3 = melee_rand('\x01');
    if ((uint)(int)(short)uVar3 / 0x147 < 0x33) {
      DAT_000c3470 = melee_object_new("PKUNK PHOENIX");
      *(ushort *)(DAT_000c3470 + 7) = *(ushort *)(param_1 + 0x1c) & 3 | 0x540;
      *(undefined2 *)(DAT_000c3470 + 8) = 1;
      DAT_000c3470[6] = FUN_00052820;
      *(int *)((int)DAT_000c3470 + 0x3f) = iVar2;
      iVar4 = melee_object_first();
      melee_object_insert_before((int)DAT_000c3470,iVar4);
    }
    if (*(int *)(param_1 + 0x43) == 0) {
      *(undefined4 *)(iVar2 + 0x2f) = 0;
    }
    else {
      play_sfx(0xead,1);
      *(undefined2 *)(param_1 + 0x20) = 0xc;
      entity_set_class(param_1,0);
      *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) | 0x460;
      bVar1 = *(byte *)(param_1 + 0x1e);
      vec_zero((undefined1 *)(param_1 + 0x26));
      uVar5 = CONCAT31((uint3)bVar1,0x20);
      for (sVar7 = 0; cVar6 = (char)((uint)uVar5 >> 8), sVar7 < 4; sVar7 = sVar7 + 1) {
        *(char *)(param_1 + 0x1e) = cVar6 + (char)uVar5;
        uVar5 = CONCAT31((int3)((uint)uVar5 >> 8),(char)uVar5 + '@');
        FUN_000528c0(param_1);
      }
      *(char *)(param_1 + 0x1e) = cVar6;
    }
  }
  if ((*(int *)(iVar2 + 0x2f) != 0) &&
     (*(byte *)(iVar2 + 0x17) = *(byte *)(iVar2 + 0x17) & 0xe0, *(short *)(param_1 + 0x20) == 1)) {
    entity_set_class(param_1,4);
    entity_set_sprite_set(param_1,0x45);
    *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 0xfb9f;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
    *(undefined4 *)(iVar2 + 0x2f) = 0;
    melee_draw_player_crew_bar
              ((ushort)((int)((*(ushort *)(param_1 + 0x1c) & 0xff) & 0xffffff02) >> 1));
  }
  return;
}

/* ---- FUN_00052be0 @ 0x00052be0  size=123 ---- */
void FUN_00052be0(int param_1)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  if (*(char *)(iVar2 + 0x27) == '\0') {
    if (((*(ushort *)(iVar2 + 0x17) & 0x10) != 0) &&
       (*(char *)(iVar2 + 0x2d) < *(char *)(iVar2 + 0x2e))) {
      do {
        uVar3 = melee_rand('\x01');
        uVar1 = *(ushort *)(&DAT_000c3456 + ((uint)(int)(short)uVar3 % 0xd) * 2);
      } while (uVar1 == DAT_000c3474);
      DAT_000c3474 = uVar1;
      play_sfx(uVar1,1);
      ship_add_energy(iVar2,'\x02');
      *(undefined1 *)(iVar2 + 0x27) = 0x10;
    }
    return;
  }
  *(char *)(iVar2 + 0x27) = *(char *)(iVar2 + 0x27) + -1;
  return;
}
