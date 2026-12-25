/* cflags: -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

extern s32 D_00221370;
extern s32 D_00221374;
extern s32 D_00221378;
extern void gs_set_blend_mode(void *, s32, s32, s32);

/* Restores blend mode 0xE and clamp mode 1, clears the vertex buffer pointers and marks the
   state cache inactive. */
void gs_state_cache_end(u8 *cache)
{
    gs_set_blend_mode(&D_00221370, 0xE, 1, 2);
    D_00221370 = 0;
    D_00221374 = 0;
    D_00221378 = 0;
    *cache = 0;
}
