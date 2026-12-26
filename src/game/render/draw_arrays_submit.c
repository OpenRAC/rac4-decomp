#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 gs_state_cache[];
extern s32 loaded_vu1_program;
extern void vu1_sprite_program_setup(void), gs_restore_default_zbuf(void *), vu1_add_primitive_packet(s32, const void *, const void *, const void *, s32, s32);
/* Sets up the VU1 program if needed and draws from separate vertex, color and texture coordinate
   arrays. */
void draw_arrays_submit(void *unused, s32 vertex_count, const void *vertices, const void *colors, const void *texcoords, s32 flags, s32 mode)
{
    if (!gs_state_cache[0])
        vu1_sprite_program_setup();
    else if (loaded_vu1_program != 8) {
        vu1_sprite_program_setup();
        gs_restore_default_zbuf(gs_state_cache);
    }
    vu1_add_primitive_packet(vertex_count, vertices, colors, texcoords, flags, mode);
}
