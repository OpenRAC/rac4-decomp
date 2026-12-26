/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad0[0x3D];
    u8 target;
    char pad3E[2];
    f32 value;
    f32 timer;
    char rest[0x8];
} State;

extern State hud_counter_states[];
extern s32 D_00221690;
extern s32 color_mix(s32, s32, f32);
extern f32 lerp_float(f32 a, f32 b, f32 t);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_element_set_color(s32, s32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern s32 gui_context_current(void);

static inline f32 clamp01(f32 x)
{
    x = x < 1.0f ? x : 1.0f;
    return x > 0.0f ? x : 0.0f;
}

/* Fades the multiplier readout in or out by 0.2 per frame and, while its pop timer runs, scales
   it down and blends its color toward white. */
void hud_multiplier_update(void)
{
    State *counter = &hud_counter_states[gui_context_current()];
    u8 visible = counter->target;
    f32 v;

    if ((f32)visible != counter->value) {
        if (visible != 0) {
            v = counter->value + 0.2f;
        } else {
            v = counter->value + -0.2f;
        }
        counter->value = clamp01(v);
        gui_element_set_alpha(ui_id_offset(&D_00221690, 5), counter->value);
    }
    if (counter->timer > 0.0f) {
        f32 scale;
        s32 color;
        f32 time_left = counter->timer - 0.1f;
        counter->value = clamp01(counter->value);
        counter->timer = time_left;
        scale = lerp_float(0.9f, 2.0f, time_left);
        color = color_mix(0x8020F0F0, 0x80FFFFFF, counter->timer);
        gui_element_set_size(ui_id_offset(&D_00221690, 5), scale, scale * 1.33333f);
        gui_element_set_color(ui_id_offset(&D_00221690, 5), color);
    }
}
