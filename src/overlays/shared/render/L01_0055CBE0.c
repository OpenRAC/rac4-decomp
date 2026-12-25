/* cflags: -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
extern void gs_set_register_cached(u64, s64, s64, u64);
extern s32 quad_corners;
/* Sets the GS test register (0x47) of the draw buffer to 0x513F1. */
void func_L01_0055CBE0(void)
{
    gs_set_register_cached((u64)&quad_corners, 0x47, 0x513F1, 0U);
}
