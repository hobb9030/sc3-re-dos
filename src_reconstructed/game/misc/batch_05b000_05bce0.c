/* ==================================================================
 * src_reconstructed/game/misc/batch_05b000_05bce0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005b000@0005b000, FUN_0005b0a0@0005b0a0, FUN_0005b0d0@0005b0d0, FUN_0005b120@0005b120, FUN_0005b160@0005b160, FUN_0005b2d0@0005b2d0, FUN_0005b300@0005b300, FUN_0005b390@0005b390, FUN_0005b3e0@0005b3e0, FUN_0005b580@0005b580, FUN_0005b5a0@0005b5a0, FUN_0005b6e0@0005b6e0, FUN_0005b710@0005b710, FUN_0005b7c0@0005b7c0, FUN_0005b800@0005b800, FUN_0005b850@0005b850, FUN_0005b880@0005b880, FUN_0005b9a0@0005b9a0, FUN_0005b9d0@0005b9d0, FUN_0005bae0@0005bae0, FUN_0005bb00@0005bb00, FUN_0005bc40@0005bc40, FUN_0005bc70@0005bc70, FUN_0005bcd0@0005bcd0, FUN_0005bce0@0005bce0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005b000 @ 0x0005b000  size=154 ---- */
undefined4 FUN_0005b000(void)

{
  bool bVar1;
  undefined4 uVar2;
  
  bVar1 = choice_is_asked(0xa7c,0);
  if (!bVar1) {
    return 0xd52;
  }
  bVar1 = choice_is_asked(0x81a1,5);
  if (!bVar1) {
    return 0xd53;
  }
  if (DAT_000b48ca == '\0') {
    return 0xd54;
  }
  if (DAT_000b48ce != '\0') {
    bVar1 = choice_is_asked(0x8450,7);
    if (!bVar1) {
      return 0xd55;
    }
  }
  uVar2 = object_is_absent('L');
  if ((char)uVar2 != '\0') {
    return 0xd56;
  }
  if ((DAT_000b4900 != '\0') && (DAT_000b4901 == '\0')) {
    return 0xd58;
  }
  return 0xffff;
}

/* ---- FUN_0005b0a0 @ 0x0005b0a0  size=43 ---- */
undefined4 FUN_0005b0a0(void)

{
  bool bVar1;
  uint in_EAX;
  undefined3 extraout_var;
  
  if (DAT_000b48c2 != '\0') {
    in_EAX = FUN_00029060();
    if ((char)in_EAX == '\0') {
      bVar1 = choice_is_asked(0xd5b,0);
      in_EAX = CONCAT31(extraout_var,bVar1);
      if (!bVar1) {
        return CONCAT31(extraout_var,1);
      }
    }
  }
  return in_EAX & 0xffffff00;
}

/* ---- FUN_0005b0d0 @ 0x0005b0d0  size=66 ---- */
undefined4 FUN_0005b0d0(void)

{
  bool bVar1;
  uint uVar2;
  
  bVar1 = choice_is_asked(0x8153,2);
  if (!bVar1) {
    return 0xd59;
  }
  if (DAT_000b48c0 == '\0') {
    return 0xd5a;
  }
  uVar2 = FUN_00029060();
  if ((char)uVar2 == '\0') {
    return 0xd5b;
  }
  return 0xffff;
}

/* ---- FUN_0005b120 @ 0x0005b120  size=51 ---- */
undefined4 FUN_0005b120(void)

{
  char cVar1;
  bool bVar2;
  uint in_EAX;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  if (DAT_000b48d1 != '\0') {
    cVar1 = race_get_class('\b');
    in_EAX = CONCAT31(extraout_var,cVar1);
    if (cVar1 != '\0') {
      bVar2 = choice_is_asked(0x80e6,6);
      in_EAX = CONCAT31(extraout_var_00,bVar2);
      if (bVar2) {
        return CONCAT31(extraout_var_00,1);
      }
    }
  }
  return in_EAX & 0xffffff00;
}

/* ---- FUN_0005b160 @ 0x0005b160  size=360 ---- */
undefined4 FUN_0005b160(void)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  
  if (DAT_000b48b0 == '\0') {
    return 0xd5c;
  }
  if (DAT_000b48d2 == '\0') {
    bVar1 = choice_is_asked(0xd5d,0);
    if (!bVar1) {
      return 0xd5d;
    }
  }
  bVar1 = choice_is_asked(0xa29,0);
  if (!bVar1) {
    return 0xd5e;
  }
  bVar1 = choice_is_asked(0x5ef,0);
  if (!bVar1) {
    return 0xd60;
  }
  uVar3 = race_test_flag('\x1c',0x40);
  if ((char)uVar3 == '\0') {
    return 0xd61;
  }
  bVar1 = choice_is_asked(0x855c,0);
  if (!bVar1) {
    return 0xd62;
  }
  bVar1 = object_test_flag('V',4);
  if (!bVar1) {
    return 0xd63;
  }
  bVar1 = object_test_flag('R',4);
  if (!bVar1) {
    return 0xd64;
  }
  bVar1 = object_test_flag('_',4);
  if ((!bVar1) && (DAT_000b4948 != '\0')) {
    return 0xd65;
  }
  bVar1 = choice_is_asked(0xcf5,0);
  if (!bVar1) {
    uVar4 = object_is_absent('Q');
    if ((char)uVar4 != '\0') {
      uVar4 = object_is_absent('_');
      if ((char)uVar4 != '\0') {
        return 0xd66;
      }
    }
  }
  if (DAT_000b48d0 != '\0') {
    iVar5 = FUN_00011fb0();
    if ((char)iVar5 == '\0') {
      return 0xd67;
    }
  }
  iVar5 = FUN_00011fb0();
  if ((char)iVar5 != '\0') {
    cVar2 = race_get_class('\b');
    if (cVar2 != '\0') {
      bVar1 = choice_is_asked(0xd68,0);
      if (!bVar1) {
        return 0xd68;
      }
    }
  }
  return 0xffff;
}

/* ---- FUN_0005b2d0 @ 0x0005b2d0  size=44 ---- */
undefined4 FUN_0005b2d0(void)

{
  bool bVar1;
  uint3 extraout_var;
  uint3 extraout_var_00;
  uint3 uVar2;
  
  bVar1 = choice_is_asked(0x490,0);
  uVar2 = extraout_var;
  if (bVar1) {
    bVar1 = object_test_flag('K',4);
    uVar2 = extraout_var_00;
    if (!bVar1) {
      return CONCAT31(extraout_var_00,1);
    }
  }
  return (uint)uVar2 << 8;
}

/* ---- FUN_0005b300 @ 0x0005b300  size=133 ---- */
undefined4 FUN_0005b300(void)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar2 = system_test_flag(0x16,2);
  if ((char)uVar2 == '\0') {
    return 0xd69;
  }
  if ((DAT_000b48e5 == '\0') && (DAT_000b4850 == 0x81)) {
    return 0xd6a;
  }
  bVar1 = object_test_flag('c',4);
  if (!bVar1) {
    bVar1 = choice_is_asked(0x611,0);
    if (bVar1) {
      return 0xd6b;
    }
  }
  if (DAT_000b48e3 == '\0') {
    uVar3 = object_is_absent('c');
    if ((char)uVar3 != '\0') {
      return 0xd6c;
    }
  }
  return 0xffff;
}

/* ---- FUN_0005b390 @ 0x0005b390  size=65 ---- */
undefined4 FUN_0005b390(void)

{
  char cVar1;
  undefined3 extraout_var;
  uint uVar2;
  undefined3 extraout_var_00;
  
  cVar1 = race_get_class('\x16');
  uVar2 = CONCAT31(extraout_var,cVar1);
  if (cVar1 == '\x02') {
    uVar2 = race_test_flag('\x02',0x40);
    if (((char)uVar2 != '\0') && (DAT_000b490f == '\0')) {
      cVar1 = race_get_class('\x02');
      uVar2 = CONCAT31(extraout_var_00,cVar1);
      if (cVar1 != '\0') {
        return CONCAT31(extraout_var_00,1);
      }
    }
  }
  return uVar2 & 0xffffff00;
}

/* ---- FUN_0005b3e0 @ 0x0005b3e0  size=403 ---- */
undefined4 FUN_0005b3e0(void)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  
  if (DAT_000b489c == '\0') {
    return 0xd6d;
  }
  if (DAT_000b48a9 == '\0') {
    return 0xd6e;
  }
  if ((DAT_000b48dc == '\0') && (DAT_000b489d == '\0')) {
    return 0xd6f;
  }
  if ((DAT_000b48a1 == '\0') && (DAT_000b4900 != '\0')) {
    return 0xd70;
  }
  if (DAT_000b48a1 != '\0') {
    bVar1 = choice_is_asked(0xf8,0);
    if (!bVar1) {
      return 0xd71;
    }
  }
  if ((DAT_000b48a1 != '\0') && (DAT_000b489d != '\0')) {
    bVar1 = choice_is_asked(0xf8,0);
    if (bVar1) {
      uVar3 = planet_test_flag(0x156,2);
      if ((char)uVar3 == '\0') {
        return 0xd72;
      }
    }
  }
  bVar1 = object_test_flag('A',4);
  if (!bVar1) {
    bVar1 = choice_is_asked(0x11b,0);
    if (bVar1) {
      return 0xd73;
    }
  }
  uVar3 = race_test_flag('\x0e',0x40);
  if ((char)uVar3 != '\0') {
    if (DAT_000b48de == '\0') {
      uVar4 = object_is_absent('A');
      if ((char)uVar4 != '\0') {
        return 0xd74;
      }
    }
    bVar1 = choice_is_asked(0x13a,0);
    if (!bVar1) {
      return 0xd75;
    }
    if (DAT_000b4852 != 0x156) {
      bVar1 = choice_is_asked(0x13c,0);
      if (!bVar1) {
        bVar1 = choice_is_asked(0xd76,0);
        if (!bVar1) {
          return 0xd76;
        }
      }
    }
    cVar2 = race_get_class('\x02');
    if (cVar2 != '\0') {
      return 0xd77;
    }
    if (DAT_000b48a0 == '\0') {
      return 0xd78;
    }
    if (DAT_000b490f == '\0') {
      return 0xd79;
    }
  }
  return 0xffff;
}

/* ---- FUN_0005b580 @ 0x0005b580  size=18 ---- */
void FUN_0005b580(void)

{
  race_test_flag('\x12',1);
  return;
}

/* ---- FUN_0005b5a0 @ 0x0005b5a0  size=307 ---- */
undefined4 FUN_0005b5a0(void)

{
  uint uVar1;
  undefined4 uVar2;
  undefined2 *puVar3;
  
  uVar1 = planet_test_flag(0x53,4);
  if ((char)uVar1 == '\0') {
    return 0xd7a;
  }
  uVar1 = planet_test_flag(0xdb,4);
  if ((char)uVar1 == '\0') {
    return 0xd7b;
  }
  uVar1 = planet_test_flag(0x177,4);
  if ((char)uVar1 == '\0') {
    return 0xd7c;
  }
  uVar1 = planet_test_flag(0x19b,4);
  if ((char)uVar1 == '\0') {
    return 0xd7d;
  }
  uVar1 = planet_test_flag(0x202,4);
  if ((char)uVar1 == '\0') {
    return 0xd7e;
  }
  uVar1 = planet_test_flag(0x235,4);
  if ((char)uVar1 == '\0') {
    return 0xd7f;
  }
  uVar1 = planet_test_flag(0x285,4);
  if ((char)uVar1 == '\0') {
    return 0xd80;
  }
  uVar1 = planet_test_flag(0x2d3,4);
  if ((char)uVar1 == '\0') {
    return 0xd81;
  }
  uVar1 = planet_test_flag(0x314,4);
  if ((char)uVar1 == '\0') {
    return 0xd82;
  }
  uVar2 = object_is_absent('S');
  if ((char)uVar2 != '\0') {
    uVar2 = object_is_absent('D');
    if ((char)uVar2 != '\0') {
      uVar2 = object_is_absent('E');
      if ((char)uVar2 != '\0') {
        puVar3 = object_get('S');
        if (*(int *)(puVar3 + 5) != 100) {
          return 0xda8;
        }
      }
    }
  }
  return 0xffff;
}

/* ---- FUN_0005b6e0 @ 0x0005b6e0  size=37 ---- */
undefined4 FUN_0005b6e0(void)

{
  bool bVar1;
  uint uVar2;
  undefined3 extraout_var;
  
  uVar2 = FUN_00011fb0();
  if ((char)uVar2 != '\0') {
    bVar1 = object_test_flag('W',4);
    uVar2 = CONCAT31(extraout_var,bVar1);
    if (!bVar1) {
      return CONCAT31(extraout_var,1);
    }
  }
  return uVar2 & 0xffffff00;
}

/* ---- FUN_0005b710 @ 0x0005b710  size=168 ---- */
undefined4 FUN_0005b710(void)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar2 = planet_test_flag(0x53,4);
  if ((char)uVar2 == '\0') {
    return 0xd83;
  }
  uVar2 = system_test_flag(0x52,1);
  if ((char)uVar2 != '\0') {
    return 0xd84;
  }
  uVar2 = planet_test_flag(0x283,4);
  if ((char)uVar2 == '\0') {
    bVar1 = choice_is_asked(0x424,0);
    if (bVar1) {
      return 0xd85;
    }
  }
  uVar3 = object_is_absent('E');
  if ((char)uVar3 != '\0') {
    bVar1 = object_test_flag('>',4);
    if (!bVar1) {
      return 0xd86;
    }
    bVar1 = object_test_flag('W',4);
    if (!bVar1) {
      return 0xd87;
    }
  }
  return 0xffff;
}

/* ---- FUN_0005b7c0 @ 0x0005b7c0  size=62 ---- */
undefined4 FUN_0005b7c0(void)

{
  uint uVar1;
  
  uVar1 = object_is_absent('I');
  if ((char)uVar1 != '\0') {
    uVar1 = object_is_absent('@');
    if ((char)uVar1 != '\0') {
      uVar1 = object_is_absent('K');
      if ((char)uVar1 != '\0') {
        uVar1 = object_is_absent('W');
        if ((char)uVar1 != '\0') {
          return CONCAT31((int3)(uVar1 >> 8),1);
        }
      }
    }
  }
  return uVar1 & 0xffffff00;
}

/* ---- FUN_0005b800 @ 0x0005b800  size=68 ---- */
undefined4 FUN_0005b800(void)

{
  bool bVar1;
  undefined4 uVar2;
  
  bVar1 = choice_is_asked(0xcfb,0);
  if (!bVar1) {
    return 0xd89;
  }
  if (DAT_000b4899 == '\0') {
    return 0xd8a;
  }
  uVar2 = object_is_absent('K');
  if ((char)uVar2 != '\0') {
    return 0xd8b;
  }
  return 0xffff;
}

/* ---- FUN_0005b850 @ 0x0005b850  size=48 ---- */
undefined4 FUN_0005b850(void)

{
  bool bVar1;
  uint in_EAX;
  undefined3 extraout_var;
  
  if (DAT_000b488c != '\0') {
    in_EAX = object_is_absent('>');
    if ((char)in_EAX != '\0') {
      bVar1 = choice_is_asked(0xd93,0);
      in_EAX = CONCAT31(extraout_var,bVar1);
      if (!bVar1) {
        return CONCAT31(extraout_var,1);
      }
    }
  }
  return in_EAX & 0xffffff00;
}

/* ---- FUN_0005b880 @ 0x0005b880  size=279 ---- */
undefined4 FUN_0005b880(void)

{
  bool bVar1;
  undefined4 uVar2;
  uint uVar3;
  
  if (DAT_000b4883 != '\0') {
    bVar1 = choice_is_asked(0x229,0);
    if (!bVar1) {
      return 0xd8d;
    }
  }
  uVar2 = object_is_absent('8');
  if ((char)uVar2 == '\0') {
    bVar1 = object_test_flag('8',4);
    if ((!bVar1) && (DAT_000b48b1 != '\0')) {
      bVar1 = choice_is_asked(0x23b,0);
      if (bVar1) {
        return 0xd8e;
      }
    }
  }
  bVar1 = choice_is_asked(0x6d7,0);
  if (!bVar1) {
    uVar2 = object_is_absent('e');
    if ((char)uVar2 != '\0') {
      return 0xd8f;
    }
  }
  bVar1 = choice_is_asked(0x82e5,0);
  if (bVar1) {
    bVar1 = choice_is_asked(0xd90,0);
    if (!bVar1) {
      return 0xd90;
    }
  }
  bVar1 = object_test_flag('U',4);
  if (!bVar1) {
    return 0xd91;
  }
  uVar2 = object_is_absent('U');
  if ((char)uVar2 != '\0') {
    bVar1 = choice_is_asked(0x306,0);
    if (!bVar1) {
      uVar3 = planet_test_flag(0x86,4);
      if ((char)uVar3 == '\0') goto LAB_0005b980;
    }
    return 0xd92;
  }
LAB_0005b980:
  if (DAT_000b48ad != '\0') {
    return 0xd93;
  }
  return 0xffff;
}

/* ---- FUN_0005b9a0 @ 0x0005b9a0  size=37 ---- */
undefined4 FUN_0005b9a0(void)

{
  bool bVar1;
  uint3 extraout_var;
  
  bVar1 = object_test_flag(':',4);
  if ((bVar1) && (DAT_000b4887 == '\0')) {
    return CONCAT31(extraout_var,1);
  }
  return (uint)extraout_var << 8;
}

/* ---- FUN_0005b9d0 @ 0x0005b9d0  size=270 ---- */
undefined4 FUN_0005b9d0(void)

{
  char cVar1;
  bool bVar2;
  uint uVar3;
  undefined4 uVar4;
  
  cVar1 = race_get_class('\x1a');
  if (cVar1 == '\0') {
    bVar2 = choice_is_asked(0xd8c,0);
    if (!bVar2) {
      return 0xd8c;
    }
  }
  bVar2 = choice_is_asked(0x68,0);
  if (bVar2) {
    uVar3 = race_test_flag('\x1b',0x40);
    if ((char)uVar3 == '\0') {
      return 0xd94;
    }
    cVar1 = race_get_class('\x1b');
    if (cVar1 == '\0') {
      uVar3 = race_test_flag('\x0e',1);
      if (((char)uVar3 == '\0') && (DAT_000b48e6 == '\0')) {
        uVar4 = object_is_absent('O');
        if ((char)uVar4 != '\0') {
          return 0xd95;
        }
      }
      bVar2 = choice_is_asked(0x667,0);
      if (!bVar2) {
        uVar4 = object_is_absent('N');
        if ((char)uVar4 != '\0') {
          return 0xd96;
        }
      }
      uVar4 = object_is_absent('Y');
      if ((char)uVar4 != '\0') {
        bVar2 = object_test_flag('M',0x80);
        if (!bVar2) {
          return 0xd98;
        }
      }
      if (DAT_000b4887 == '\0') {
        bVar2 = object_test_flag('M',0x80);
        if (bVar2) {
          return 0xd99;
        }
      }
    }
  }
  return 0xffff;
}

/* ---- FUN_0005bae0 @ 0x0005bae0  size=18 ---- */
void FUN_0005bae0(void)

{
  system_test_flag(0x7a,4);
  return;
}

/* ---- FUN_0005bb00 @ 0x0005bb00  size=310 ---- */
undefined4 FUN_0005bb00(void)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined2 *puVar4;
  
  uVar2 = system_test_flag(0x82,2);
  if ((char)uVar2 == '\0') {
    return 0xd9a;
  }
  bVar1 = object_test_flag('9',4);
  if (!bVar1) {
    return 0xd9b;
  }
  if (DAT_000b490a == '\0') {
    return 0xd9c;
  }
  bVar1 = choice_is_asked(0x998,0);
  if (!bVar1) {
    return 0xd9d;
  }
  uVar2 = system_test_flag(0x83,2);
  if ((char)uVar2 == '\0') {
    bVar1 = choice_is_asked(0xd1b,0);
    if (bVar1) {
      return 0xd9f;
    }
  }
  uVar3 = object_is_absent('S');
  if ((char)uVar3 != '\0') {
    uVar3 = object_is_absent('D');
    if ((char)uVar3 != '\0') {
      uVar3 = object_is_absent('E');
      if ((char)uVar3 != '\0') {
        puVar4 = object_get('S');
        if (*(int *)(puVar4 + 5) != 100) {
          return 0xd9e;
        }
        if (DAT_000b4852 == 0x3f5) {
          return 0xda1;
        }
        return 0xda0;
      }
    }
  }
  if (DAT_000b4890 == '\0') {
    return 0xffff;
  }
  uVar2 = race_test_flag('\t',0x40);
  if ((char)uVar2 == '\0') {
    return 0xda2;
  }
  uVar3 = object_is_absent('^');
  if ((char)uVar3 == '\0') {
    return 0xda3;
  }
  bVar1 = race_met_enough();
  if (!bVar1) {
    return 0xda4;
  }
  return 0xda5;
}

/* ---- FUN_0005bc40 @ 0x0005bc40  size=36 ---- */
int FUN_0005bc40(void)

{
  DAT_000b4864 = DAT_000b4864 + 1;
  if (DAT_000b4864 == 0x10) {
    DAT_000b4864 = 0;
  }
  return DAT_000b4864;
}

/* ---- FUN_0005bc70 @ 0x0005bc70  size=92 ---- */
undefined4 FUN_0005bc70(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  undefined4 uVar5;
  
  iVar2 = DAT_000b4864;
  uVar5 = 0xffff;
  while( true ) {
    iVar3 = DAT_000b4864;
    FUN_0005bc40();
    iVar1 = iVar3 * 8;
    if (((*(int *)(&DAT_000dba88 + iVar1) == 0) ||
        (cVar4 = (**(code **)(&DAT_000dba88 + iVar1))(), cVar4 != '\0')) &&
       (uVar5 = (*(code *)(&PTR_FUN_000dba8c)[iVar3 * 2])(), (short)uVar5 != -1)) break;
    if ((DAT_000b4864 == iVar2) || ((short)uVar5 != -1)) {
      return 0xda5;
    }
  }
  return uVar5;
}

/* ---- FUN_0005bcd0 @ 0x0005bcd0  size=7 ---- */
undefined2 FUN_0005bcd0(void)

{
  return DAT_000b4860;
}

/* ---- FUN_0005bce0 @ 0x0005bce0  size=26 ---- */
undefined * FUN_0005bce0(void)

{
  uint uVar1;
  
  uVar1 = FUN_0006171c();
  return (&PTR_s_I_m_stuck__I_need_a_helpful_hint_000dbb08)[uVar1 % 0xb];
}
