/* cflags: */
/* C from the PAL source src/pal/game/render/gs_set_blend_secondary_entry.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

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
extern s32 gs_secondary_blend_by_index[];
extern Entry gs_secondary_blend_packets[];
extern u32 *display_list_cursor;

/* Selects entry id of the second table: id 1 means the entry mapped from the current index (2 when none).
 * Queues a packet pointing at the entry when its value differs from the current secondary one. */
void gs_set_blend_secondary_entry(void *unused, s32 id)
{
    if (gs_state_cache.enabled == 0)
        return;
    if (id == 0)
        return;
    if (id == 1) {
        if (gs_state_cache.index == -1)
            id = 2;
        else
            id = gs_secondary_blend_by_index[gs_state_cache.index];
    }
    if (gs_state_cache.selector != id && gs_state_cache.current_secondary == gs_secondary_blend_packets[id].value) {
        gs_state_cache.selector = id;
        return;
    }
    if (gs_state_cache.current_secondary == gs_secondary_blend_packets[id].value)
        return;
    display_list_cursor[0] = 0x30000002;
    display_list_cursor[1] = (u32)&gs_secondary_blend_packets[id];
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000002;
    gs_state_cache.selector = id;
    gs_state_cache.current_secondary = gs_secondary_blend_packets[id].value;
    display_list_cursor += 4;
}
