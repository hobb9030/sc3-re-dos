/* ==================================================================
 * src_reconstructed/game/misc/batch_02a7a0_02b5c0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0002a7a0@0002a7a0, FUN_0002a820@0002a820, FUN_0002a850@0002a850, FUN_0002a8d0@0002a8d0, FUN_0002a910@0002a910, FUN_0002aa60@0002aa60, FUN_0002abd0@0002abd0, FUN_0002ac00@0002ac00, FUN_0002ac30@0002ac30, FUN_0002ac70@0002ac70, FUN_0002aca0@0002aca0, FUN_0002ace0@0002ace0, FUN_0002ad10@0002ad10, FUN_0002ad40@0002ad40, FUN_0002ae20@0002ae20, FUN_0002ae50@0002ae50, FUN_0002af20@0002af20, FUN_0002b030@0002b030, FUN_0002b0c0@0002b0c0, FUN_0002b190@0002b190, FUN_0002b1e0@0002b1e0, FUN_0002b290@0002b290, FUN_0002b2e0@0002b2e0, FUN_0002b360@0002b360, FUN_0002b5c0@0002b5c0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0002a7a0 @ 0x0002a7a0  size=124 ---- */
char * FUN_0002a7a0(char param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  if (param_1 == '\0') {
    uVar1 = planet_test_flag(DAT_000b4852,0x200);
    if ((char)uVar1 != '\0') {
      uVar1 = planet_test_flag(DAT_000b4852,0x1000);
      if ((char)uVar1 == '\0') {
        uVar2 = object_is_absent('S');
        if ((char)uVar2 != '\0') {
          uVar2 = object_is_absent('D');
          if ((char)uVar2 != '\0') {
            uVar2 = object_is_absent('E');
            if ((char)uVar2 != '\0') {
              return "Collect anti-matter with";
            }
          }
        }
      }
    }
    return "!Collect anti-matter with";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  artifact_skim_rainbow_world();
  return (char *)0x0;
}

/* ---- FUN_0002a820 @ 0x0002a820  size=39 ---- */
char * FUN_0002a820(char param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  race_dialog_start('\n',0x4e1,param_3);
  return (char *)0x0;
}

/* ---- FUN_0002a850 @ 0x0002a850  size=124 ---- */
char * FUN_0002a850(char param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  if (param_1 == '\0') {
    uVar1 = planet_test_flag(DAT_000b4852,0x200);
    if ((char)uVar1 != '\0') {
      uVar1 = planet_test_flag(DAT_000b4852,0x1000);
      if ((char)uVar1 == '\0') {
        uVar2 = object_is_absent('S');
        if ((char)uVar2 != '\0') {
          uVar2 = object_is_absent('D');
          if ((char)uVar2 != '\0') {
            uVar2 = object_is_absent('E');
            if ((char)uVar2 != '\0') {
              return "Use";
            }
          }
        }
      }
    }
    return "!Use";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  artifact_skim_rainbow_world();
  return (char *)0x0;
}

/* ---- FUN_0002a8d0 @ 0x0002a8d0  size=60 ---- */
char * FUN_0002a8d0(char param_1,undefined4 param_2,undefined4 param_3)

{
  ushort uVar1;
  
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  if (DAT_000b4899 == '\0') {
    uVar1 = 0x4b8;
  }
  else {
    uVar1 = 0x4ba;
  }
  race_dialog_start('\n',uVar1,param_3);
  return (char *)0x0;
}

/* ---- FUN_0002a910 @ 0x0002a910  size=33 ---- */
char * FUN_0002a910(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf(
             "Gazing at the mysterious Sun Device fills you with nostalgic memories of past conquests."
             );
  return (char *)0x0;
}

/* ---- FUN_0002aa60 @ 0x0002aa60  size=101 ---- */
char * FUN_0002aa60(char param_1,undefined4 param_2,undefined4 param_3)

{
  bool bVar1;
  char *pcVar2;
  
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  bVar1 = object_test_flag('M',0x40);
  if (bVar1) {
    bVar1 = object_test_flag('M',0x80);
    if (!bVar1) {
      race_dialog_start('\n',0x4ce,param_3);
      return (char *)0x0;
    }
    pcVar2 = "It\'s the repaired Ultron. Everything looks A-OK.";
  }
  else {
    pcVar2 = "It\'s the damaged Ultron.";
  }
  text_printf(pcVar2,param_2);
  return (char *)0x0;
}

/* ---- FUN_0002abd0 @ 0x0002abd0  size=33 ---- */
char * FUN_0002abd0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("The odd-looking Vux Encrustation Matrix contains traces of Vux genetic material.");
  return (char *)0x0;
}

/* ---- FUN_0002ac00 @ 0x0002ac00  size=48 ---- */
void FUN_0002ac00(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  object_mark_used('O');
  object_mark_used('N');
  object_consume('P');
  race_dialog_start('\n',0x517,param_3);
  return;
}

/* ---- FUN_0002ac30 @ 0x0002ac30  size=54 ---- */
char * FUN_0002ac30(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if ((char)param_1 != '\0') {
    if ((char)param_1 != '\x01') {
      return (char *)0x0;
    }
    FUN_0002ac00(param_1,param_2,param_3);
    return (char *)0x0;
  }
  uVar1 = object_is_absent('O');
  if (((char)uVar1 != '\0') && (DAT_000b48e1 != '\0')) {
    return "Combine with Vyro-Ingo Matrix";
  }
  return "!Use";
}

/* ---- FUN_0002ac70 @ 0x0002ac70  size=33 ---- */
char * FUN_0002ac70(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("The Vyro-Ingo Encrustation Matrix contains traces of Vyro-Ingo genetic material.");
  return (char *)0x0;
}

/* ---- FUN_0002aca0 @ 0x0002aca0  size=54 ---- */
char * FUN_0002aca0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if ((char)param_1 != '\0') {
    if ((char)param_1 != '\x01') {
      return (char *)0x0;
    }
    FUN_0002ac00(param_1,param_2,param_3);
    return (char *)0x0;
  }
  uVar1 = object_is_absent('N');
  if (((char)uVar1 != '\0') && (DAT_000b48e1 != '\0')) {
    return "Combine with Vux Matrix";
  }
  return "!Use";
}

/* ---- FUN_0002ace0 @ 0x0002ace0  size=33 ---- */
char * FUN_0002ace0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf(
             "It\'s the fused encrustation matrix, created when you successfully joined the Vux and Vyro-Ingo matrices."
             );
  return (char *)0x0;
}

/* ---- FUN_0002ad10 @ 0x0002ad10  size=39 ---- */
char * FUN_0002ad10(char param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  race_dialog_start('\n',0x4df,param_3);
  return (char *)0x0;
}

/* ---- FUN_0002ad40 @ 0x0002ad40  size=220 ---- */
char * FUN_0002ad40(char param_1,undefined4 param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  undefined4 unaff_EBX;
  
  if (param_1 == '\0') {
    uVar1 = object_is_absent('_');
    if ((char)uVar1 != '\0') {
      uVar2 = planet_test_flag(DAT_000b4852,0x800);
      if ((char)uVar2 != '\0') {
        return "Use";
      }
    }
    return "!Use";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  race_dialog_start('\n',0x4e0,unaff_EBX);
  DAT_000b48d0 = 1;
  planet_set_flag(DAT_000b4852,0x800,'\0');
  iVar3 = fleet_get_or_create(DAT_000b4852,'\0');
  fleet_add_ship(iVar3,0x1c,-1);
  colony_reset_priority(DAT_000b4852,1);
  iVar3 = FUN_00011fb0();
  if ((char)iVar3 != '\0') {
    race_set_class('\b','\0');
    object_mark_used('Q');
    object_mark_used('V');
    object_mark_used('R');
    object_mark_used('_');
  }
  return (char *)0x0;
}

/* ---- FUN_0002ae20 @ 0x0002ae20  size=33 ---- */
char * FUN_0002ae20(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("These are the comatose bodies the Harika gave you. They look pretty out of it.");
  return (char *)0x0;
}

/* ---- FUN_0002ae50 @ 0x0002ae50  size=39 ---- */
char * FUN_0002ae50(char param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  race_dialog_start('\n',0x4e3,param_3);
  return (char *)0x0;
}

/* ---- FUN_0002af20 @ 0x0002af20  size=39 ---- */
char * FUN_0002af20(char param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  race_dialog_start('\n',0x4ab,param_3);
  return (char *)0x0;
}

/* ---- FUN_0002b030 @ 0x0002b030  size=33 ---- */
char * FUN_0002b030(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("It\'s an Overlord-seeking Larvacide Missile. Be careful where you point that thing!")
  ;
  return (char *)0x0;
}

/* ---- FUN_0002b0c0 @ 0x0002b0c0  size=33 ---- */
char * FUN_0002b0c0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf(
             "You gaze with pride at the serum your technical staff produced to annihilate the tiny Xchaggers."
             );
  return (char *)0x0;
}

/* ---- FUN_0002b190 @ 0x0002b190  size=69 ---- */
char * FUN_0002b190(char param_1,undefined4 param_2,undefined4 param_3)

{
  bool bVar1;
  
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  bVar1 = object_test_flag('Z',0x40);
  race_dialog_start('\n',bVar1 + 0x542,param_3);
  return (char *)0x0;
}

/* ---- FUN_0002b1e0 @ 0x0002b1e0  size=33 ---- */
char * FUN_0002b1e0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("It\'s an Ortog,  sir.");
  return (char *)0x0;
}

/* ---- FUN_0002b290 @ 0x0002b290  size=70 ---- */
char * FUN_0002b290(char param_1,undefined4 param_2,undefined4 param_3)

{
  bool bVar1;
  ushort uVar2;
  
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  bVar1 = object_test_flag('W',0x40);
  if (bVar1) {
    uVar2 = 0x4bd;
  }
  else {
    uVar2 = 0x4bb;
  }
  race_dialog_start('\n',uVar2,param_3);
  return (char *)0x0;
}

/* ---- FUN_0002b2e0 @ 0x0002b2e0  size=39 ---- */
char * FUN_0002b2e0(char param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  race_dialog_start('\n',0x4fe,param_3);
  return (char *)0x0;
}

/* ---- FUN_0002b360 @ 0x0002b360  size=33 ---- */
char * FUN_0002b360(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf(
             "The sentience collection device bears little resemblance to anything you\'re familiar with. With it you have the ability to collect small amounts of sentience from sentient beings without necessarily killing them."
             );
  return (char *)0x0;
}

/* ---- FUN_0002b5c0 @ 0x0002b5c0  size=6 ---- */
undefined4 FUN_0002b5c0(void)

{
  return DAT_000c0b44;
}
