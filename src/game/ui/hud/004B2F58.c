#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x7C];
    s32 unk80;
    u8 pad84[0xDC];
    u8 unk160;
} Type3096A8;

extern s32 func_0046A350(void);
extern s32 func_0046A358(void);
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void func_00497980(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004B3E20(void);
extern s32 gui_element_set_position(s32, f32, f32);
extern void gui_element_get_position(s32, void *, f32 *);
extern s32 D_00221748;
extern Type3096A8 results_screen_state;

/* If either reward mask is nonzero, slides the summary panels off screen and releases the stat
   sounds before the reward steps. */
void func_004B2F58(void) {
    f32 sp0;
    f32 sp4;
    s32 moving;

    if (func_0046A350() == 0 && func_0046A358() == 0) {
        results_screen_state.unk160 = 0;
        results_screen_state.unk0++;
        return;
    }
    moving = 0;
    if (results_screen_state.unk80 != 0) {
        gui_element_get_position(ui_id_offset(&D_00221748, 7), &sp0, &sp4);
        if (math_approach_fraction(&sp4, 0.22999999f, 0.3f, 0.01f) != 0.0f) {
            moving = 1;
            gui_element_set_position(ui_id_offset(&D_00221748, 7), sp0, sp4);
        }
        if (moving == 0) {
            func_004B3E20();
            results_screen_state.unk80 = 0;
            results_screen_state.unk160 = 0;
            results_screen_state.unk0++;
        }
    } else {
        if (results_screen_state.unk160 == 0) {
            results_screen_state.unk160 = 1;
            func_00497980(0x2D);
        }
        gui_element_get_position(ui_id_offset(&D_00221748, 0xF), &sp0, &sp4);
        if (math_approach_fraction(&sp0, 1.35f, 0.3f, 0.01f) != 0.0f) {
            moving = 1;
            gui_element_set_position(ui_id_offset(&D_00221748, 0xF), sp0, sp4);
        }
        gui_element_get_position(ui_id_offset(&D_00221748, 1), &sp0, &sp4);
        if (math_approach_fraction(&sp4, 0.7f, 0.3f, 0.01f) != 0.0f) {
            moving = 1;
            gui_element_set_position(ui_id_offset(&D_00221748, 1), sp0, sp4);
        }
        if (moving == 0) {
            results_screen_state.unk160 = 0;
            results_screen_state.unk80 = 1;
        }
    }
}
