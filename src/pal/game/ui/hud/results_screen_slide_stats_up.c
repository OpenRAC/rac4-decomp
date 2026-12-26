/* cflags: -Os -G8 */
#include "common.h"
#include "pal/menu_context.h"
#include "pal/menu_flow.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern f32 math_approach_fraction_pal(f32 *value, f32 target, f32 fraction, f32 minimum);
extern s32 gui_element_set_position(s32 handle, f32 x, f32 y);
extern s32 gui_element_get_position(s32 handle, f32 *x, f32 *y);

/* Slide item 7's Y toward 0.23 while gate is set, then clear started and advance. */
void results_screen_slide_stats_up(void)
{
    PalMenuFlow *flow = &results_screen_state;
    f32 x;
    f32 y;

    if (flow->gate == 0) {
        goto finish;
    }
    gui_element_get_position(ui_id_offset(&D_L00_002228D8, 7), &x, &y);
    if (math_approach_fraction_pal(&y, 0.22999999f, 0.3f, 0.01f) == 0.0f) {
        goto finish;
    }
    gui_element_set_position(ui_id_offset(&D_L00_002228D8, 7), x, y);
    return;

finish:
    flow->started = 0;
    results_screen_state.state++;
}
