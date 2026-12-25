#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern s32 D_30ECC0_[];
#define D_30ECC0 (D_30ECC0_[0])

/* Clears dirty bit 1 (unused part) of the current player's tip list screen. */
void func_004CDEC8(void) {
    s32 *temp_v0;

    temp_v0 = (s32 *)((u32)&D_30ECC0 + (gui_context_current() * 0x280));
    temp_v0[2] = temp_v0[2] & ~1;
}
