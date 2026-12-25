#include "common.h"
/* Advances the sheet's scroll level by its speed and wraps it back once it passes 1. */
void func_L01_003CF948(void *moby) {
    f32 level;
    void *pvars;

    pvars = (*(void **)((u8 *)(moby) + 0xAC));
    level = (*(f32 *)((u8 *)(pvars) + 8)) + (*(f32 *)((u8 *)(pvars) + 0xC));
    (*(f32 *)((u8 *)(pvars) + 8)) = level;
    if (level > 1.0f) {
        (*(f32 *)((u8 *)(pvars) + 8)) = (f32) (level - 1.0f);
    }
}
