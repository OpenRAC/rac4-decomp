#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern int gui_context_current(void);
extern char quick_select[];
extern int quick_select_widgets;
extern s32 gui_element_set_alpha(s32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
/* Scale the selected channel and adjust its output values. */
void quick_select_apply_fade(void)
{
    char *p = quick_select + gui_context_current() * 0xB8;
    float a = *(float *)(p + 0x30) * *(float *)(p + 0x34);
    gui_element_set_alpha(quick_select_widgets, a);
    gui_element_set_position(quick_select_widgets, (1.0f - a) * -0.3f + 0.5f, 0.5f);
}
