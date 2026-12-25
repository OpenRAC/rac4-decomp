#include "common.h"
#include "names/level_00.h"

extern s32 mp_session;
extern void func_L00_00779598(s32, s32);

/* Calls the multiplayer menu helper with the word at offset 0x64 of the global object and a zero flag. */
void func_L00_00708980(void) {
    func_L00_00779598(*(s32 *)((u8 *)mp_session + 0x64), 0);
}
