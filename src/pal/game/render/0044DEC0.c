#include "common.h"
#include "names/pal/game_data.h"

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
extern s32 D_003D7A80[];
extern Entry D_003D7AC0[];
extern u32 *display_list_cursor;

/* Selects entry id of the second table: id 1 means the entry mapped from the current index (2 when none).
 * Queues a packet pointing at the entry when its value differs from the current secondary one. */
void func_0044DEC0(void *unused, s32 id)
{
    if (gs_state_cache.enabled == 0)
        return;
    if (id == 0)
        return;
    if (id == 1) {
        if (gs_state_cache.index == -1)
            id = 2;
        else
            id = D_003D7A80[gs_state_cache.index];
    }
    if (gs_state_cache.selector != id && gs_state_cache.current_secondary == D_003D7AC0[id].value) {
        gs_state_cache.selector = id;
        return;
    }
    if (gs_state_cache.current_secondary == D_003D7AC0[id].value)
        return;
    display_list_cursor[0] = 0x30000002;
    display_list_cursor[1] = (u32)&D_003D7AC0[id];
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000002;
    gs_state_cache.selector = id;
    gs_state_cache.current_secondary = D_003D7AC0[id].value;
    display_list_cursor += 4;
}
