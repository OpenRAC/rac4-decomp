#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 D_00171D38[];
extern s32 av_options_page;
extern void func_00497980(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_element_set_fill_fraction(s32, s32, s32, f32, f32);

/* Adds the step (102 units each) to the setting at +0x10 of D_00171D38, clamped to 0 to 1024,
   and redraws its bar; probably a volume. */
void func_004BA240(s32 step) {
    s32 bar;
    if (step != 0) {
        D_00171D38[4] += (s32)((f32)step * 102.4f);
        if (D_00171D38[4] > 0x400 || D_00171D38[4] < 0) {
            func_00497980(4);
        } else {
            func_00497980(0x11);
        }
        {
            s32 v = D_00171D38[4];
            if (v > 0x400) {
                v = 0x400;
            }
            if (v < 0) {
                v = 0;
            }
            D_00171D38[4] = v;
        }
    }
    bar = ui_id_offset(&av_options_page, 0x1C);
    gui_element_set_fill_fraction(bar, ui_id_offset(&av_options_page, 0x1D), 0, (f32)D_00171D38[4] * 0.0009765625f, 0.0f);
}
