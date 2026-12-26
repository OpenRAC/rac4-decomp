#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GsStateCache {
    u8 enabled;
    u8 unknown1[3];
    s32 blend_mode;
    s32 clamp_mode;
    s32 selector;
    u8 unknown10[8];
    u64 alpha_reg;
    u64 clamp_reg;
    u64 fog_color_reg;
    u64 test_reg;
    u64 tex1_reg;
    u8 unknown40[8];
    u64 zbuf_reg;
} GsStateCache;

typedef struct Entry {
    u8 prefix[0x10];
    u64 key;
    u8 pad18[8];
    u64 key20;
    u8 pad28[8];
} Entry;

extern GsStateCache gs_state_cache;
extern Entry gs_blend_mode_packets[];
extern u32 *display_list_cursor;
extern s32 D_002209B8;
u8 D_0021EC30[5] = { 0, 1, 0, 1, 0 };

extern void gs_restore_default_tex1(unsigned int a1);
extern void gs_restore_default_zbuf(unsigned int a1);
extern void gs_set_clamp_mode(void *unused, s32 id);
extern void gs_set_blend_secondary_entry(void *arg0, s32 arg1);

/* Queues a reference to a three-quadword packet in the display list. */
static inline void emit_entry(void *packet)
{
    display_list_cursor[0] = 0x30000003;
    display_list_cursor[1] = (u32)packet;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000003;
    display_list_cursor += 4;
}

/* Selects blend mode index and clamp mode id: queues the prepared packet only when the cached
   values differ, then restores default depth and filter settings. */
void gs_set_blend_mode(void *context, s32 blend_mode, s32 clamp_mode, s32 arg3)
{
    GsStateCache *cache = &gs_state_cache;
    u64 key;
    s32 mask;

    if (gs_state_cache.enabled == 0) {
        gs_restore_default_tex1((u32)cache);
        emit_entry(&gs_blend_mode_packets[blend_mode]);
        gs_set_clamp_mode(context, clamp_mode);
        return;
    }
    key = gs_blend_mode_packets[blend_mode].key;
    mask = (key & ~0xFF) ? -1 : 0xFF;
    if (cache->blend_mode == blend_mode) {
        if ((cache->alpha_reg & mask) == (key & mask) && cache->test_reg == gs_blend_mode_packets[blend_mode].key20) {
            gs_restore_default_zbuf((u32)cache);
            gs_restore_default_tex1((u32)cache);
            gs_set_clamp_mode(context, clamp_mode);
            gs_set_blend_secondary_entry(context, arg3);
            return;
        }
    } else if ((cache->alpha_reg & mask) == (key & mask) && cache->test_reg == gs_blend_mode_packets[blend_mode].key20) {
        cache->blend_mode = blend_mode;
        gs_restore_default_zbuf((u32)cache);
        gs_restore_default_tex1((u32)cache);
        gs_set_clamp_mode(context, clamp_mode);
        gs_set_blend_secondary_entry(context, arg3);
        return;
    }
    emit_entry(&gs_blend_mode_packets[blend_mode]);
    gs_state_cache.blend_mode = blend_mode;
    gs_state_cache.alpha_reg = gs_blend_mode_packets[blend_mode].key;
    gs_state_cache.test_reg = gs_blend_mode_packets[blend_mode].key20;
    gs_restore_default_zbuf((u32)&gs_state_cache);
    gs_restore_default_tex1((u32)&gs_state_cache);
    gs_set_clamp_mode(context, clamp_mode);
    gs_set_blend_secondary_entry(context, arg3);
    if (D_0021EC30[blend_mode] != 0) {
        D_002209B8 |= 1;
    }
}
