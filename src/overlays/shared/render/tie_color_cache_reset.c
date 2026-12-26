#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *tie_instances;
extern u8 *tie_instances_end;
extern s32 tie_cache_memory;
extern s32 tie_cache_head;
extern s32 tie_cache_tail;
extern s32 tie_cache_used_size;
extern u8 *tie_cache_descriptors;
extern u8 *split_view_tie_instances[];
extern u8 *view_tie_instances_ends[];
extern s32 view_tie_color_heads[];
extern s32 view_tie_color_tails[];
extern s32 view_tie_color_sizes[];
extern s32 tie_cache_memory_address[];
extern u8 D_0032C700[];
extern s32 *hero_count_ptr;

// Reset the particle-style record pool, and each per-view pool when there is more than one view.
void tie_color_cache_reset(void) {
    u8 *p;
    u8 *q;
    s32 i;

    tie_cache_memory = tie_cache_memory_address[0];
    tie_cache_descriptors = D_0032C700;
    tie_cache_head = 0;
    tie_cache_tail = 0;
    tie_cache_used_size = 0;
    for (q = tie_instances; q != tie_instances_end; q += 0x20) {
        *(s16 *)(q + 0x16) = 0;
        *(u16 *)(q + 0x14) = 0xFFFF;
        q[0x1F] = 0xFF;
    }
    if (*hero_count_ptr >= 2) {
        for (i = 0; i < *hero_count_ptr; i++) {
            view_tie_color_heads[i] = 0;
            view_tie_color_tails[i] = 0;
            view_tie_color_sizes[i] = 0;
            for (p = split_view_tie_instances[i]; p != view_tie_instances_ends[i]; p += 0x20) {
                *(s16 *)(p + 0x16) = 0;
                *(u16 *)(p + 0x14) = 0xFFFF;
                p[0x1F] = 0xFF;
            }
        }
    }
}
