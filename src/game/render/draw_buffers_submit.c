#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    const void *a, *b, *c;
} Data;
extern char gs_state_cache[];
extern s32 loaded_vu1_program;
extern void vu1_sprite_program_setup(void);
extern void gs_restore_default_zbuf(void *);
extern void vu1_add_primitive_packet(s32, const void *, const void *, const void *, s32, s32);
/* Sets up the VU1 program if needed and draws the vertex, color and texture coordinate arrays of
   a buffer set. */
void draw_buffers_submit(Data *buffers, s32 vertex_count, s32 b, s32 c)
{
    if (!*(u8 *)gs_state_cache)
        vu1_sprite_program_setup();
    else if (loaded_vu1_program != 8) {
        vu1_sprite_program_setup();
        gs_restore_default_zbuf(gs_state_cache);
    }
    vu1_add_primitive_packet(vertex_count, buffers->a, buffers->b, buffers->c, b, c);
}
