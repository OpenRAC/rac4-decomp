#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 active;
    u8 f1[0x0F];
    s32 f10;
    u8 f14[0x2C];
    s64 tex0;
} GsStateCache;

extern GsStateCache gs_state_cache;
extern s32 hud_group_find_element(s32, s32);
extern s64 hud_texture_get_tex0(s32);
extern void gs_add_register_write(s32, s64, s32);

/* Looks up a texture value from two numbers and sets the texture register when it differs from
   the cached one. */
void gs_set_texture_by_lookup(s32 arg0, s32 arg1, s32 arg2)
{
    s64 tex0;
    if (gs_state_cache.active == 0) {
        tex0 = hud_texture_get_tex0(hud_group_find_element(arg1, arg2));
        gs_add_register_write(6, tex0, 0);
        return;
    }
    tex0 = hud_texture_get_tex0(hud_group_find_element(arg1, arg2));
    if (gs_state_cache.tex0 != tex0) {
        gs_state_cache.tex0 = tex0;
        gs_add_register_write(6, tex0, 1);
        gs_state_cache.f10 = 0x7C;
    }
}
