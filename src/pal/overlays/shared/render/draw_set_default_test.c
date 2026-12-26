/* cflags: -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
extern void gs_set_register_cached_pal(u64, s64, s64, u64);
extern s32 quad_corners;
/* Sets the GS test register (0x47) of the draw buffer to 0x513F1. */
void draw_set_default_test(void)
{
    gs_set_register_cached_pal((u64)&quad_corners, 0x47, 0x513F1, 0U);
}
