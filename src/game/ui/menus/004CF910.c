#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern s32 D_316D00_[];
#define D_316D00 (D_316D00_[0])

/* Clears dirty bit 1 (unused part) of the current player's help log screen. */
void func_004CF910(void) {
    s32 *temp_v0;

    temp_v0 = (s32 *)((u32)&D_316D00 + (gui_context_current() * 0x9E0));
    temp_v0[2] = temp_v0[2] & ~1;
}
