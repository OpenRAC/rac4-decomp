#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void gs_add_register_write(u32 a0, u64 a1, s32 a2);
extern u8 gs_state_cache_short[];

// Forwards a 64-bit value to `gs_add_register_write` when `gs_state_cache_short` is active and the stored value changed.
void gs_set_tex0_cached(s32 unused, u64 arg1) {
    if (gs_state_cache_short[0] == 0) {
        gs_add_register_write(6, arg1, 0);
        return;
    }
    if (*(u64 *)(gs_state_cache_short + 0x40) != arg1) {
        *(u64 *)(gs_state_cache_short + 0x40) = arg1;
        gs_add_register_write(6, arg1, 1);
        *(s32 *)(gs_state_cache_short + 0x10) = 0x7C;
    }
}
