/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct HudPopup {
    s32 f0;
    u32 color;
    f32 time_left;
    f32 scale;
    f32 blend;
    f32 blend_scale;
    u32 blend_color;
    s32 f1C;
    s32 f20;
    s32 flags;
} HudPopup;

extern HudPopup hud_popup_shared_short;

extern s32 gui_element_set_visible(u32 handle, s32 enabled);
extern u32 color_mix(u32 from, u32 to, f32 blend);
extern f32 lerp_float(f32 a, f32 b, f32 t);
extern s32 gui_element_set_color_by_id(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_element_set_size(u32 handle, f32 a, f32 b);

/* Decay the color and scale blend, then fade out once the timer falls below one. */
void hud_popup_shared_icon_fade(void)
{
    u32 color;
    f32 scale;
    f32 t;

    hud_popup_shared_short.time_left -= 0.05f;
    if (hud_popup_shared_short.time_left <= 0.0f) {
        hud_popup_shared_short.blend = 0.0f;
        gui_element_set_visible(0xE0001, 0);
        hud_popup_shared_short.flags &= ~1;
        return;
    }
    color = hud_popup_shared_short.color;
    scale = hud_popup_shared_short.scale;
    if (0.0f < hud_popup_shared_short.blend) {
        color = color_mix(color, hud_popup_shared_short.blend_color, hud_popup_shared_short.blend);
        scale *= lerp_float(1.0f, hud_popup_shared_short.blend_scale, hud_popup_shared_short.blend);
        t = hud_popup_shared_short.blend - 0.1f;
        hud_popup_shared_short.blend = t > 0.0f ? t : 0.0f;
    }
    if (hud_popup_shared_short.time_left < 1.0f) {
        color = ((u32)(s32)((f32)(color >> 24) * hud_popup_shared_short.time_left) << 24) | (color & 0xFFFFFF);
        scale *= lerp_float(2.0f, 1.0f, hud_popup_shared_short.time_left);
        gui_element_set_color_by_id(0xE0001, (s32)(hud_popup_shared_short.time_left * 64.0f) << 24);
    }
    if (hud_popup_shared_short.time_left < 1.0f || 0.0f < hud_popup_shared_short.blend) {
        gui_element_set_color(0xE0001, color);
        gui_element_set_size(0xE0001, scale, scale);
    }
}
