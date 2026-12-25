#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
/* DD78 id0..4 proved by all36 D960 caller paths and E200 searches;
 * see build/parallel05/c/0044DD78-complete-id-proof.json.
 * Shared State extent0x50: D960 key+30, D8E0+38, D860+48. */
typedef struct State {
    u8 enabled;
    u8 unknown1[3];
    s32 index;
    s32 selected;
    s32 selector;
    u8 unknown10[8];
    u64 primary_key;
    u64 current;
    u64 current_secondary;
    u64 key30;
    u64 key38;
    u8 unknown40[8];
    u64 key48;
} State;
typedef struct Entry {
    u8 prefix[0x10];
    u64 value;
    u8 tail[8];
} Entry;
extern State gs_state_cache;
extern Entry gs_clamp_mode_packets[];
extern u32 *display_list_cursor;
/* Selects clamp mode id, queuing its prepared packet only when the cached clamp value differs.
   Id 0 leaves it unchanged. */
void gs_set_clamp_mode(void *unused, s32 clamp_mode)
{
    if (gs_state_cache.enabled == 0) {
        if (clamp_mode == 0)
            return;
        display_list_cursor[0] = 0x30000002;
        display_list_cursor[1] = (u32)&gs_clamp_mode_packets[clamp_mode];
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0x50000002;
        display_list_cursor += 4;
        return;
    }
    if (clamp_mode == 0)
        return;
    if (gs_state_cache.selected != clamp_mode && gs_state_cache.current == gs_clamp_mode_packets[clamp_mode].value) {
        gs_state_cache.selected = clamp_mode;
        return;
    }
    if (gs_state_cache.current == gs_clamp_mode_packets[clamp_mode].value)
        return;
    display_list_cursor[0] = 0x30000002;
    display_list_cursor[1] = (u32)&gs_clamp_mode_packets[clamp_mode];
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000002;
    gs_state_cache.selected = clamp_mode;
    gs_state_cache.current = gs_clamp_mode_packets[clamp_mode].value;
    display_list_cursor += 4;
}
