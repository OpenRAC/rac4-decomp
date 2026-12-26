#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    u8 enabled;
    u8 unknown1[3];
    s32 index;
    s32 selected;
    s32 selector;
    s32 texture;
    u8 unknown14[4];
    u64 primary_key;
    u64 current;
    u64 current_secondary;
    u64 key30;
    u64 key38;
    u64 tex0_reg;
    u64 key48;
} State;
extern State gs_state_cache;
extern u64 texture_cache_get_tex0(s32 texture, s32 mode);
extern void gs_add_register_write(s32 reg, u64 value, s32 retained_mode);
/* Sets the texture register for a texture number, queuing it only when the cached value changes. */
void gs_set_texture(void *context, s32 texture)
{
    u64 key;
    if (gs_state_cache.enabled == 0) {
        gs_add_register_write(6, texture_cache_get_tex0(texture, 1), 0);
        return;
    }
    if (gs_state_cache.texture != texture) {
        key = texture_cache_get_tex0(texture, 1);
        if (gs_state_cache.tex0_reg != key) {
            gs_state_cache.tex0_reg = key;
            gs_add_register_write(6, key, 1);
        }
        gs_state_cache.texture = texture;
    }
}
