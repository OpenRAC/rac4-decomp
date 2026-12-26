#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    const void *a, *b, *c;
} Args;
extern unsigned char gs_state_cache[];
extern int loaded_vu1_program;
extern void vu1_sprite_program_setup(void), gs_restore_default_zbuf(void *), vu1_add_primitive_packet(s32, const void *, const void *, const void *, s32, s32);
/* Sets up the VU1 program if needed and draws four vertices from a buffer set. */
void draw_buffers_submit_quad(Args *buffers, int flags)
{
    if (!gs_state_cache[0])
        vu1_sprite_program_setup();
    else if (loaded_vu1_program != 8) {
        vu1_sprite_program_setup();
        gs_restore_default_zbuf(gs_state_cache);
    }
    vu1_add_primitive_packet(4, buffers->a, buffers->b, buffers->c, flags, 1);
}
