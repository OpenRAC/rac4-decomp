/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/levels.h"
/* Empties a squad command entry; does nothing for a null entry. */
void squad_command_clear(s32 arg0, void *command) {
    if (command != NULL) {
        (*(s32 *)((u8 *)(command) + 0xC)) = 0;
        (*(s32 *)((u8 *)(command) + 8)) = -1;
        (*(s32 *)((u8 *)(command) + 4)) = 0;
        (*(s32 *)((u8 *)(command) + 0)) = 0;
        (*(s32 *)((u8 *)(command) + 0x10)) = 0;
    }
}
