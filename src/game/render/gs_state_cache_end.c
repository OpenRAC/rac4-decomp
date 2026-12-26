/* cflags: -G0 -mno-split-addresses */
/* C from the PAL source src/pal/game/render/gs_state_cache_end.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 D_00221270;
extern s32 ribbon_strip_colors;
extern s32 ribbon_strip_uvs;
extern void gs_set_blend_mode(void *, s32, s32, s32);

/* Restores blend mode 0xE and clamp mode 1, clears the vertex buffer pointers and marks the
   state cache inactive. */
void gs_state_cache_end(u8 *cache)
{
    gs_set_blend_mode(&D_00221270, 0xE, 1, 2);
    D_00221270 = 0;
    ribbon_strip_colors = 0;
    ribbon_strip_uvs = 0;
    *cache = 0;
}
