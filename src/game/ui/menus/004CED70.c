#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern s32 D_30F820_[];
#define D_30F820 (D_30F820_[0])

/* Clears dirty bit 1 (unused part) of the current player's level challenge list screen. */
void func_004CED70(void) {
    s32 *temp_v0;

    temp_v0 = (s32 *)((u32)&D_30F820 + (gui_context_current() * 0x103C));
    temp_v0[2] = temp_v0[2] & ~1;
}
