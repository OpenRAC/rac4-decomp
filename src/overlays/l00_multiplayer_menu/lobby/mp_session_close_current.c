#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_session;
extern void mp_session_close_session(s32, s32);

/* Calls the multiplayer menu helper with the word at offset 0x64 of the global object and a zero flag. */
void mp_session_close_current(void) {
    mp_session_close_session(*(s32 *)((u8 *)mp_session + 0x64), 0);
}
