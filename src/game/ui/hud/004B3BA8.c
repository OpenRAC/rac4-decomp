#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 unk0;
    u8 pad4[0x80];
    s32 unk84;
    u8 pad88[0xD8];
    u8 unk160;
} Type3096A8;
extern Type3096A8 results_screen_state;
extern s32 D_002214D0;
extern s32 D_00221748;
extern s32 ui_id_offset(s32 *arg0, s32 arg1);

extern u32 D_0021F354;

extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void func_00497980(s32 sound);
extern s32 gui_element_set_position(s32 handle, f32 x, f32 y);
extern s32 gui_element_get_position(s32 handle, f32 *x, f32 *y);
extern s32 func_0048A2F8(void *manager, u32 id, f32 duration);
extern s32 func_0048A230(s32 unused, s32 id, s32 *out);
extern void func_00497EB8(s32 arg0, s32 arg1);

/* Slide items 7, 15 and 1 to their targets; once none moved and the request check returns 0, advance the menu state. */
void func_004B3BA8(void)
{
    f32 x;
    f32 y;
    s32 busy = 0;

    if (results_screen_state.unk160 == 0) {
        results_screen_state.unk160 = 1;
        func_00497980(0x2D);
        func_0048A2F8(&D_002214D0, D_0021F354, 0.5f);
    }
    gui_element_get_position(ui_id_offset(&D_00221748, 7), &x, &y);
    if (math_approach_fraction(&x, -0.5f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        gui_element_set_position(ui_id_offset(&D_00221748, 7), x, y);
    }
    gui_element_get_position(ui_id_offset(&D_00221748, 0xF), &x, &y);
    if (math_approach_fraction(&x, 1.35f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        gui_element_set_position(ui_id_offset(&D_00221748, 0xF), x, y);
    }
    gui_element_get_position(ui_id_offset(&D_00221748, 1), &x, &y);
    if (math_approach_fraction(&y, 0.7f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        gui_element_set_position(ui_id_offset(&D_00221748, 1), x, y);
    }
    if (func_0048A230((s32)&D_002214D0, D_0021F354, NULL) != 0) {
        busy = 1;
    }
    if (busy == 0) {
        results_screen_state.unk160 = 0;
        results_screen_state.unk0++;
        func_00497EB8(0, 0);
    }
}
