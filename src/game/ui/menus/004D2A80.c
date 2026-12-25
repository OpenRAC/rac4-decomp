#include "common.h"
#include "names/game.h"

// Calls the callback at +0x10 of the current object's 0x1C-byte D_31B6B0 entry with a zero argument.
extern s32 gui_context_current(void);
extern u8 D_31B6B0[];

/* Calls the choice callback of the current player's difficulty screen with 0. */
void func_004D2A80(void) {
    u8 *screen = D_31B6B0 + gui_context_current() * 0x1C;
    ((void (*)(s32))(*(s32 *)(screen + 0x10)))(0);
}
