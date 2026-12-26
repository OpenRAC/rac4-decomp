/* cflags: -ffast-math */
#include "pal/menu_context.h"
#include "pal/menu_state_00309940.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* PAL reconstruction adapted from the retained 004B5138 attempt. */
extern s32 color_mix_pal(s32 color, s32 target, f32 blend);
extern f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper);
extern void gui_element_set_fill_fraction_pal(s32 first, s32 second, s32 third, f32 value, f32 bias);
extern s32 gui_element_set_color(s32 handle, u32 value);

/* Redraws the meter: blends the color by the delay timer and fills two bars with the smaller and
   larger of the shown and real values. */
void meter_overlay_draw(void)
{
    s32 color;
    color = color_mix_pal(meter_overlay_state[0].color, 0x80FFFFFF, math_unlerp_clamped((f32)meter_overlay_state[0].f28, 15.0f, 30.0f));
    gui_element_set_color(ui_id_offset(&D_L00_002228E8, 4), color);
    gui_element_set_fill_fraction_pal(ui_id_offset(&D_L00_002228E8, 3), ui_id_offset(&D_L00_002228E8, 5), meter_overlay_state[0].f34,
                  meter_overlay_state[0].target < meter_overlay_state[0].current ? meter_overlay_state[0].target : meter_overlay_state[0].current, 0.0f);
    gui_element_set_fill_fraction_pal(ui_id_offset(&D_L00_002228E8, 3), ui_id_offset(&D_L00_002228E8, 4), meter_overlay_state[0].f34,
                  meter_overlay_state[0].target > meter_overlay_state[0].current ? meter_overlay_state[0].target : meter_overlay_state[0].current, 0.0f);
}
