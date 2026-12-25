#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 prefix[0x14];
    s32 value;
} Config;
extern Config D_00171D38;
extern s32 av_options_page;
extern void func_00497980(s32);
extern s32 ui_id_offset(s32 *, s32);
extern void gui_element_set_fill_fraction(s32, s32, s32, f32, f32);
/* Adds the step (102 units each) to the setting at +0x14 of D_00171D38, clamped to 0 to 1024,
   and redraws its bar; probably a volume. */
void func_004BA508(s32 step)
{
    s32 value;
    s32 bar, fill;
    if (step) {
        D_00171D38.value += (s32)((f32)step * 102.4f);
        if ((u32)D_00171D38.value >= 1025U)
            func_00497980(4);
        else
            func_00497980(17);
        value = D_00171D38.value;
        if (value >= 1025)
            value = 1024;
        if (value <= -1)
            value = 0;
        D_00171D38.value = value;
    }
    bar = ui_id_offset(&av_options_page, 25);
    fill = ui_id_offset(&av_options_page, 26);
    gui_element_set_fill_fraction(bar, fill, 0, (f32)D_00171D38.value * 0.0009765625f, 0.0f);
}
