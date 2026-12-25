#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    const void *a, *b, *c;
} Args;
extern unsigned char gs_state_cache[];
extern int loaded_vu1_program;
extern void func_0044AD28(void), gs_restore_default_zbuf(void *), func_0044CE08(s32, const void *, const void *, const void *, s32, s32);
/* Sets up the VU1 program if needed and draws four vertices from a buffer set. */
void draw_buffers_submit_quad(Args *buffers, int flags)
{
    if (!gs_state_cache[0])
        func_0044AD28();
    else if (loaded_vu1_program != 8) {
        func_0044AD28();
        gs_restore_default_zbuf(gs_state_cache);
    }
    func_0044CE08(4, buffers->a, buffers->b, buffers->c, flags, 1);
}
