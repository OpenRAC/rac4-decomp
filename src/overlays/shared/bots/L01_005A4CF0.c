#include "common.h"

/* Writes a value to the word at +0x10 of a squad command entry, probably the member that claims
   it, and returns the entry. */
u8 *func_L01_005A4CF0(s32 claimer, u8 *command) {
    *(s32 *)(command + 0x10) = claimer;
    return command;
}
