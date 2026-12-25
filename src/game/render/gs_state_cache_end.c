/* cflags: -G0 -mno-split-addresses */
/* C from the PAL source src/pal/game/render/gs_state_cache_end.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"

extern s32 D_00221270;
extern s32 D_00221274;
extern s32 D_00221278;
extern void gs_set_blend_mode(void *, s32, s32, s32);

/* Restores blend mode 0xE and clamp mode 1, clears the vertex buffer pointers and marks the
   state cache inactive. */
void gs_state_cache_end(u8 *cache)
{
    gs_set_blend_mode(&D_00221270, 0xE, 1, 2);
    D_00221270 = 0;
    D_00221274 = 0;
    D_00221278 = 0;
    *cache = 0;
}
