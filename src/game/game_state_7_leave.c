/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void game_state_request_previous(s32 arg0, s32 arg1);
extern void gfx_set_fill_color(s32 arg0, s32 arg1, s32 arg2);
extern u8 view_render_params_short[];
extern u32 moby_list_end_short;
extern s32 moby_array;

// Clears bit 0x80 of the u16 at 0x34 in each 0x100-byte record from `moby_array` up to `moby_list_end_short`, after two setup calls.
void game_state_7_leave(void) {
    u8 *p;

    game_state_request_previous(0, 0);
    p = view_render_params_short;
    gfx_set_fill_color(*(s32 *)(p + 0x25C), *(s32 *)(p + 0x260), *(s32 *)(p + 0x264));
    p = (u8 *)moby_array;
    while ((u32)p < moby_list_end_short) {
        *(u16 *)(p + 0x34) &= 0xFF7F;
        p += 0x100;
    }
}
