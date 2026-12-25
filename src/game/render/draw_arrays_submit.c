#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 gs_state_cache[];
extern s32 loaded_vu1_program;
extern void func_0044AD28(void), gs_restore_default_zbuf(void *), func_0044CE08(s32, const void *, const void *, const void *, s32, s32);
/* Sets up the VU1 program if needed and draws from separate vertex, color and texture coordinate
   arrays. */
void draw_arrays_submit(void *unused, s32 vertex_count, const void *vertices, const void *colors, const void *texcoords, s32 flags, s32 mode)
{
    if (!gs_state_cache[0])
        func_0044AD28();
    else if (loaded_vu1_program != 8) {
        func_0044AD28();
        gs_restore_default_zbuf(gs_state_cache);
    }
    func_0044CE08(vertex_count, vertices, colors, texcoords, flags, mode);
}
