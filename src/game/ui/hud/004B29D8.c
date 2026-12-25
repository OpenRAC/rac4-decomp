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

extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void func_00497980(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32, f32, f32);
extern void gui_element_get_position(s32, void *, f32 *);
extern s32 D_00221748;
extern Type3096A8 results_screen_state;

/* When there are stat rows, slides panel 7 to the middle of the screen before advancing. */
void func_004B29D8(void) {
    f32 sp0;
    f32 sp4;

    if (results_screen_state.unk84 == 0) {
        results_screen_state.unk0++;
        return;
    }
    {
        if (results_screen_state.unk160 == 0) {
            results_screen_state.unk160 = 1;
            func_00497980(0x2A);
        }
        gui_element_get_position(ui_id_offset(&D_00221748, 7), &sp0, &sp4);
        if (math_approach_fraction(&sp4, 0.5f, 0.3f, 0.01f) != 0.0f) {
            gui_element_set_position(ui_id_offset(&D_00221748, 7), sp0, sp4);
            return;
        }
        func_00497980(0x37);
        results_screen_state.unk160 = 0;
    }
    results_screen_state.unk0++;
}
