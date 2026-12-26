#include "common.h"
#include "names/levels.h"

/* Writes a value to the word at +0x10 of a squad command entry, probably the member that claims
   it, and returns the entry. */
u8 *squad_command_claim(s32 claimer, u8 *command) {
    *(s32 *)(command + 0x10) = claimer;
    return command;
}
