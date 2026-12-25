#include "pal/menu_context.h"

#include "pal/menu_flow.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern f32 func_004760C0(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void func_004985F0(s32 sound);
extern s32 func_005052D0(s32 handle, f32 x, f32 y);
extern s32 gui_element_get_position(s32 handle, f32 *x, f32 *y);

/* Move item 7 to its target and start the 60-tick hold. */
void func_004B33E8(void)
{
    f32 x;
    f32 y;

    if (results_screen_state.started == 0) {
        results_screen_state.started = 1;
        func_004985F0(0x2A);
    }
    gui_element_get_position(ui_id_offset(&D_L00_002228D8, 7), &x, &y);
    if (func_004760C0(&x, 0.5f, 0.3f, 0.01f) != 0.0f) {
        func_005052D0(ui_id_offset(&D_L00_002228D8, 7), x, y);
        return;
    }
    func_004985F0(0x36);
    results_screen_state.timer = 0x3C;
    results_screen_state.started = 0;
    results_screen_state.state++;
}

/* Skip the hidden panel or move item 15 into position for the 20-tick hold. */
void func_004B39A0(void)
{
    f32 x;
    f32 y;

    if (results_screen_state.entryCount == 0) {
        results_screen_state.started = 0;
        results_screen_state.state++;
        return;
    }
    if (results_screen_state.started == 0) {
        results_screen_state.started = 1;
        func_004985F0(0x2E);
    }
    gui_element_get_position(ui_id_offset(&D_L00_002228D8, 0xF), &x, &y);
    if (func_004760C0(&x, 0.5f, 0.3f, 0.01f) != 0.0f) {
        func_005052D0(ui_id_offset(&D_L00_002228D8, 0xF), x, y);
        return;
    }
    results_screen_state.timer = 0x14;
    results_screen_state.started = 0;
    results_screen_state.state++;
}
