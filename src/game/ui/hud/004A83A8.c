#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern int gui_context_current(void);
extern char quick_select[];
extern int D_00221650;
extern s32 gui_element_set_alpha(s32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
/* Scale the selected channel and adjust its output values. */
void func_004A83A8(void)
{
    char *p = quick_select + gui_context_current() * 0xB8;
    float a = *(float *)(p + 0x30) * *(float *)(p + 0x34);
    gui_element_set_alpha(D_00221650, a);
    gui_element_set_position(D_00221650, (1.0f - a) * -0.3f + 0.5f, 0.5f);
}
