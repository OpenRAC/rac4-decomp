/* cflags: -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 D_00221370;
extern s32 ribbon_strip_colors;
extern s32 ribbon_strip_uvs;
extern void gs_set_blend_mode(void *, s32, s32, s32);

/* Restores blend mode 0xE and clamp mode 1, clears the vertex buffer pointers and marks the
   state cache inactive. */
void gs_state_cache_end(u8 *cache)
{
    gs_set_blend_mode(&D_00221370, 0xE, 1, 2);
    D_00221370 = 0;
    ribbon_strip_colors = 0;
    ribbon_strip_uvs = 0;
    *cache = 0;
}
