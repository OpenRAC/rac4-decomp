/* cflags: -ffast-math */
#include "pal/menu_context.h"
#include "pal/menu_state_00309940.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* PAL reconstruction adapted from the retained 004B5138 attempt. */
extern s32 func_00454480(s32 color, s32 target, f32 blend);
extern f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper);
extern void func_00498818(s32 first, s32 second, s32 third, f32 value, f32 bias);
extern s32 func_005063C0(s32 handle, u32 value);

/* Redraws the meter: blends the color by the delay timer and fills two bars with the smaller and
   larger of the shown and real values. */
void meter_overlay_draw(void)
{
    s32 color;
    color = func_00454480(meter_overlay_state[0].color, 0x80FFFFFF, math_unlerp_clamped((f32)meter_overlay_state[0].f28, 15.0f, 30.0f));
    func_005063C0(ui_id_offset(&D_L00_002228E8, 4), color);
    func_00498818(ui_id_offset(&D_L00_002228E8, 3), ui_id_offset(&D_L00_002228E8, 5), meter_overlay_state[0].f34,
                  meter_overlay_state[0].target < meter_overlay_state[0].current ? meter_overlay_state[0].target : meter_overlay_state[0].current, 0.0f);
    func_00498818(ui_id_offset(&D_L00_002228E8, 3), ui_id_offset(&D_L00_002228E8, 4), meter_overlay_state[0].f34,
                  meter_overlay_state[0].target > meter_overlay_state[0].current ? meter_overlay_state[0].target : meter_overlay_state[0].current, 0.0f);
}
