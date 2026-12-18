/* ==================================================================
 * src_reconstructed/game/misc/batch_0299a0_02a770.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_000299a0@000299a0, FUN_00029e70@00029e70, FUN_00029ed0@00029ed0, FUN_00029f00@00029f00, FUN_00029f60@00029f60, FUN_00029f90@00029f90, FUN_0002a1d0@0002a1d0, FUN_0002a260@0002a260, FUN_0002a2c0@0002a2c0, FUN_0002a2f0@0002a2f0, FUN_0002a320@0002a320, FUN_0002a350@0002a350, FUN_0002a3c0@0002a3c0, FUN_0002a480@0002a480, FUN_0002a4b0@0002a4b0, FUN_0002a4e0@0002a4e0, FUN_0002a510@0002a510, FUN_0002a530@0002a530, FUN_0002a570@0002a570, FUN_0002a5e0@0002a5e0, FUN_0002a620@0002a620, FUN_0002a650@0002a650, FUN_0002a6c0@0002a6c0, FUN_0002a6f0@0002a6f0, FUN_0002a770@0002a770
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_000299a0 @ 0x000299a0  size=28 ---- */
undefined4 FUN_000299a0(char param_1)

{
  if (param_1 != -1) {
    return *(undefined4 *)(&DAT_000b49c2 + param_1 * 0x22);
  }
  return 0;
}

/* ---- FUN_00029e70 @ 0x00029e70  size=87 ---- */
char * FUN_00029e70(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if ((char)param_1 == '\0') {
    uVar1 = object_is_absent('d');
    if ((char)uVar1 != '\0') {
      uVar1 = object_is_absent('[');
      if ((char)uVar1 != '\0') {
        uVar1 = object_is_absent('\\');
        if ((char)uVar1 != '\0') {
          uVar1 = object_is_absent(']');
          if ((char)uVar1 != '\0') {
            return "Assemble";
          }
        }
      }
    }
    return "!Assemble";
  }
  if ((char)param_1 != '\x01') {
    return (char *)0x0;
  }
  assemble_sentience_collector(param_1,param_2,param_3);
  return (char *)0x0;
}

/* ---- FUN_00029ed0 @ 0x00029ed0  size=33 ---- */
char * FUN_00029ed0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf(
             "It\'s the incredible Sentience Notation Device. Who knows how useful this device may prove?"
             );
  return (char *)0x0;
}

/* ---- FUN_00029f00 @ 0x00029f00  size=87 ---- */
char * FUN_00029f00(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if ((char)param_1 == '\0') {
    uVar1 = object_is_absent('d');
    if ((char)uVar1 != '\0') {
      uVar1 = object_is_absent('[');
      if ((char)uVar1 != '\0') {
        uVar1 = object_is_absent('\\');
        if ((char)uVar1 != '\0') {
          uVar1 = object_is_absent(']');
          if ((char)uVar1 != '\0') {
            return "Assemble";
          }
        }
      }
    }
    return "!Assemble";
  }
  if ((char)param_1 != '\x01') {
    return (char *)0x0;
  }
  assemble_sentience_collector(param_1,param_2,param_3);
  return (char *)0x0;
}

/* ---- FUN_00029f60 @ 0x00029f60  size=33 ---- */
char * FUN_00029f60(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf(
             "It\'s the wonderful Plasma Regroover, that we know has something to do with Precursor terraforming."
             );
  return (char *)0x0;
}

/* ---- FUN_00029f90 @ 0x00029f90  size=282 ---- */
char * FUN_00029f90(char param_1)

{
  undefined1 *puVar1;
  bool bVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  
  if (param_1 != '\0') {
    if (param_1 == '\x01') {
      text_printf("The Plasma Regroover frees the Deep Child from the confines of its Mycon host.");
      for (iVar5 = 0; iVar4 = fleet_count(), iVar5 < iVar4; iVar5 = iVar5 + 1) {
        psVar3 = (short *)fleet_get(iVar5);
        if (((psVar3 != (short *)0x0) && (DAT_000b4850 == *psVar3)) &&
           (iVar4 = fleet_get_ship_race(iVar5), (char)iVar4 == '\x0f')) {
          fleet_set_side(iVar5,0);
          for (puVar1 = *(undefined1 **)(psVar3 + 0x16); puVar1 != (undefined1 *)0x0;
              puVar1 = *(undefined1 **)(puVar1 + 4)) {
            *puVar1 = 7;
          }
        }
        colony_set_race(DAT_000b4852,7);
        colony_reset_priority(DAT_000b4852,0);
        object_set_flag('X',0x80,'\x01');
      }
    }
    return (char *)0x0;
  }
  bVar2 = object_test_flag('X',0x40);
  if ((bVar2) && (bVar2 = object_test_flag('X',0x80), !bVar2)) {
    for (iVar5 = 0; iVar4 = fleet_count(), iVar5 < iVar4; iVar5 = iVar5 + 1) {
      psVar3 = (short *)fleet_get(iVar5);
      if (((psVar3 != (short *)0x0) && (DAT_000b4850 == *psVar3)) &&
         (iVar4 = fleet_get_ship_race(iVar5), (char)iVar4 == '\x0f')) {
        return "Activate";
      }
    }
  }
  return "!Activate";
}

/* ---- FUN_0002a1d0 @ 0x0002a1d0  size=93 ---- */
char * FUN_0002a1d0(undefined4 param_1)

{
  undefined4 uVar1;
  
  if ((char)param_1 == '\0') {
    uVar1 = object_is_absent('M');
    if ((char)uVar1 == '\0') {
      return "!Use";
    }
    uVar1 = object_is_absent('`');
    if ((char)uVar1 != '\0') {
      uVar1 = object_is_absent('a');
      if ((char)uVar1 != '\0') {
        uVar1 = object_is_absent('b');
        if ((char)uVar1 != '\0') {
          return "Fix Ultron with";
        }
      }
    }
    return "!Fix Ultron with";
  }
  if ((char)param_1 != '\x01') {
    return (char *)0x0;
  }
  repair_ultron(param_1);
  return (char *)0x0;
}

/* ---- FUN_0002a260 @ 0x0002a260  size=93 ---- */
char * FUN_0002a260(undefined4 param_1)

{
  undefined4 uVar1;
  
  if ((char)param_1 == '\0') {
    uVar1 = object_is_absent('M');
    if ((char)uVar1 == '\0') {
      return "!Use";
    }
    uVar1 = object_is_absent('`');
    if ((char)uVar1 != '\0') {
      uVar1 = object_is_absent('a');
      if ((char)uVar1 != '\0') {
        uVar1 = object_is_absent('b');
        if ((char)uVar1 != '\0') {
          return "Fix Ultron with";
        }
      }
    }
    return "!Fix Ultron with";
  }
  if ((char)param_1 != '\x01') {
    return (char *)0x0;
  }
  repair_ultron(param_1);
  return (char *)0x0;
}

/* ---- FUN_0002a2c0 @ 0x0002a2c0  size=33 ---- */
char * FUN_0002a2c0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("You gaze with pride at the beautiful Red Spiral Rail.");
  return (char *)0x0;
}

/* ---- FUN_0002a2f0 @ 0x0002a2f0  size=33 ---- */
char * FUN_0002a2f0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("It\'s the empty Xchagger Ship Hives.");
  return (char *)0x0;
}

/* ---- FUN_0002a320 @ 0x0002a320  size=33 ---- */
char * FUN_0002a320(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf(
             "It\'s the elusive Variance Key to the C.U.D. that you\'ve traveled to the ends of the quadrant for."
             );
  return (char *)0x0;
}

/* ---- FUN_0002a350 @ 0x0002a350  size=111 ---- */
char * FUN_0002a350(char param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  ushort uVar2;
  
  if (param_1 != '\0') {
    if (param_1 != '\x01') {
      return (char *)0x0;
    }
    if (DAT_000b4886 == '\0') {
      uVar2 = 0x52c;
    }
    else {
      uVar2 = 0x532;
    }
    DAT_000b4884 = param_1;
    race_dialog_start('\n',uVar2,param_3);
    return (char *)0x0;
  }
  if (DAT_000b4852 == 0xaa) {
    uVar1 = object_is_absent('e');
    if ((((char)uVar1 != '\0') && (DAT_000b4884 == '\0')) || (DAT_000b4886 != '\0')) {
      return "Use";
    }
  }
  return "!Use";
}

/* ---- FUN_0002a3c0 @ 0x0002a3c0  size=39 ---- */
char * FUN_0002a3c0(char param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  race_dialog_start('\n',0x53a,param_3);
  return (char *)0x0;
}

/* ---- FUN_0002a480 @ 0x0002a480  size=33 ---- */
char * FUN_0002a480(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf(
             "Thank goodness you\'ve got the Daktaklakpak Translation Filter. Without it, they\'d be unintelligible."
             );
  return (char *)0x0;
}

/* ---- FUN_0002a4b0 @ 0x0002a4b0  size=33 ---- */
char * FUN_0002a4b0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("There can be no doubt about it. These Mmrnmhrm parts are severely damaged.");
  return (char *)0x0;
}

/* ---- FUN_0002a4e0 @ 0x0002a4e0  size=33 ---- */
char * FUN_0002a4e0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("This data pack contains the unfathomable True Name of the Eternal Ones.");
  return (char *)0x0;
}

/* ---- FUN_0002a510 @ 0x0002a510  size=30 ---- */
char * FUN_0002a510(char param_1)

{
  if (param_1 == '\0') {
    return "Research using ship\'s computer";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  FUN_000601e0(
              "Against their better judgement, the tech team connects the data pack to the ship\'s central computer. Soon the lights flicker. Power losses are reported ship-wide. You discover that the computer is draining resources away from \"non-essential\" functions. Unfortunately, according to the now-deranged computer, the definition of \"non-essential\" soon includes such unimportant operations as life-support."
              );
  return (char *)0x0;
}

/* ---- FUN_0002a530 @ 0x0002a530  size=50 ---- */
char * FUN_0002a530(char param_1)

{
  char *pcVar1;
  
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  if (DAT_000b48ad == '\0') {
    pcVar1 = "You haven\'t yet found a use for this strange-looking Precursor artifact.";
  }
  else {
    pcVar1 = 
    "With the initialization code you\'ve obtained, this data pack enables you to re-initialize the Daktaklakpak\'s programming."
    ;
  }
  text_printf(pcVar1);
  return (char *)0x0;
}

/* ---- FUN_0002a570 @ 0x0002a570  size=111 ---- */
char * FUN_0002a570(char param_1)

{
  uint uVar1;
  
  if (param_1 != '\0') {
    if (param_1 != '\x01') {
      return (char *)0x0;
    }
    DAT_000b48b4 = param_1;
    uVar1 = race_test_flag('\x04',0x20);
    if ((char)uVar1 == '\0') {
      race_set_flag('\x04',0x20,'\x01');
    }
    text_printf("You activate the data pack. It quietly hums.");
    return (char *)0x0;
  }
  if ((DAT_000b48ad != '\0') && (DAT_000b48b4 == '\0')) {
    return "Activate";
  }
  return "!Activate";
}

/* ---- FUN_0002a5e0 @ 0x0002a5e0  size=56 ---- */
char * FUN_0002a5e0(char param_1)

{
  if (param_1 == '\0') {
    if (DAT_000b48b4 != '\0') {
      return "Deactivate";
    }
    return "!Deactivate";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  DAT_000b48b4 = 0;
  text_printf("You deactivate the data pack. The soothing humming ceases.");
  return (char *)0x0;
}

/* ---- FUN_0002a620 @ 0x0002a620  size=39 ---- */
char * FUN_0002a620(char param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  race_dialog_start('\n',0x51a,param_3);
  return (char *)0x0;
}

/* ---- FUN_0002a650 @ 0x0002a650  size=112 ---- */
char * FUN_0002a650(char param_1)

{
  bool bVar1;
  undefined4 uVar2;
  
  if (param_1 == '\0') {
    uVar2 = object_is_absent('M');
    if ((char)uVar2 != '\0') {
      bVar1 = object_test_flag('M',0x40);
      if (bVar1) {
        return "Fix Ultron with";
      }
    }
    return "!Fix Ultron with";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  object_mark_used('Y');
  text_printf(
             "Your tech team uses the Brass Ratchet to make the final repairs to the Ultron. After they finish, your misgivings vanish. You can sense that the Utwig\'s treasure is functional again."
             );
  object_set_flag('M',0x80,'\x01');
  return (char *)0x0;
}

/* ---- FUN_0002a6c0 @ 0x0002a6c0  size=33 ---- */
char * FUN_0002a6c0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("As far as you\'re able to tell, these Mmrnmhrm parts look as good as new.");
  return (char *)0x0;
}

/* ---- FUN_0002a6f0 @ 0x0002a6f0  size=33 ---- */
char * FUN_0002a6f0(char param_1)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  text_printf("It\'s a conc rock.");
  return (char *)0x0;
}

/* ---- FUN_0002a770 @ 0x0002a770  size=39 ---- */
char * FUN_0002a770(char param_1,undefined4 param_2,undefined4 param_3)

{
  if (param_1 == '\0') {
    return "Examine";
  }
  if (param_1 != '\x01') {
    return (char *)0x0;
  }
  race_dialog_start('\n',0x4e2,param_3);
  return (char *)0x0;
}
