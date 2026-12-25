#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    u8 pad4[0x160 - 4];
    u8 f160;
    u8 pad161[3];
    s32 f164;
} Unk30F4A8;

extern Unk30F4A8 results_screen_state;
extern u8 D_00221748;

s32 ui_id_offset(void *, s32);
void gui_element_get_position(s32, f32 *, f32 *);
f32 math_approach_fraction(f32 *, f32, f32, f32);
void gui_element_set_position(s32, f32, f32);

/* Slides panel 7 toward y 0.23 when there are unlocks to show, then advances to the next step. */
void func_004B2610(void) {
    f32 sp0;
    f32 sp4;

    if (results_screen_state.f164 != 0) {
        gui_element_get_position(ui_id_offset(&D_00221748, 7), &sp0, &sp4);
        if (math_approach_fraction(&sp4, 0.22999999f, 0.3f, 0.01f) != 0.0f) {
            gui_element_set_position(ui_id_offset(&D_00221748, 7), sp0, sp4);
        } else {
            results_screen_state.f160 = 0;
            results_screen_state.f0++;
        }
    } else {
        results_screen_state.f160 = 0;
        results_screen_state.f0++;
    }
}
