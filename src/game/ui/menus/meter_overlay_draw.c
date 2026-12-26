/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 meter_overlay_widgets;
typedef struct {
    s32 unknown00;
    s32 phase;
    f32 current;
    f32 target;
    s32 base_color;
    s32 color;
    u8 pad18[8];
    f32 progress;
    u8 unknown24;
    u8 flag25;
    u8 pad26[2];
    s32 delay_timer;
    u8 update;
    u8 pad2D[3];
    f32 accumulator;
    s32 f34;
} MeterOverlayState;
extern MeterOverlayState meter_overlay_state[];

/* PAL reconstruction adapted from the retained 004B5138 attempt. */
extern s32 color_mix(s32 color, s32 target, f32 blend);
extern f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper);
extern void gui_element_set_fill_fraction(s32 first, s32 second, s32 third, f32 value, f32 bias);
extern s32 gui_element_set_color(s32 handle, u32 value);

/* Redraws the meter: blends the color by the delay timer and fills two bars with the smaller and
   larger of the shown and real values. */
void meter_overlay_draw(void)
{
    s32 color;
    color = color_mix(meter_overlay_state[0].color, 0x80FFFFFF, math_unlerp_clamped((f32)meter_overlay_state[0].delay_timer, 15.0f, 30.0f));
    gui_element_set_color(ui_id_offset(&meter_overlay_widgets, 4), color);
    gui_element_set_fill_fraction(ui_id_offset(&meter_overlay_widgets, 3), ui_id_offset(&meter_overlay_widgets, 5), meter_overlay_state[0].f34,
                  meter_overlay_state[0].target < meter_overlay_state[0].current ? meter_overlay_state[0].target : meter_overlay_state[0].current, 0.0f);
    gui_element_set_fill_fraction(ui_id_offset(&meter_overlay_widgets, 3), ui_id_offset(&meter_overlay_widgets, 4), meter_overlay_state[0].f34,
                  meter_overlay_state[0].target > meter_overlay_state[0].current ? meter_overlay_state[0].target : meter_overlay_state[0].current, 0.0f);
}
