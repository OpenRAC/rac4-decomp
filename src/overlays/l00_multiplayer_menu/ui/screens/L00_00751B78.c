#include "common.h"
#include "names/game.h"
#include "names/level_00.h"

extern void copy_aligned(void *, const void *, u32);
extern s32 mp_profile_records[];
extern s32 D_1DFD70[];

/* Restores the menu's saved table. */
void func_L00_00751B78(void) {
    copy_aligned(mp_profile_records, D_1DFD70, 0xF00);
}
