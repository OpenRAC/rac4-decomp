#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad[0x88];
    f32 f88;
    char pad8C[0x10];
    f32 f9C;
    char tail[0x18];
} QuickSelect;
extern QuickSelect quick_select[];
extern s32 quick_select_widgets;
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);
// Combines two fractions of the current entry of `quick_select` and feeds them to two calls on handle 0x24.
void quick_select_apply_center_fade(void)
{
    s32 index = gui_context_current();
    QuickSelect *p = (QuickSelect *)((u32)index * 0xB8 + (u32)quick_select);
    f32 v = 1.0f - (1.0f - p->f9C) * (1.0f - p->f88);
    gui_element_set_position(ui_id_offset(&quick_select_widgets, 0x24), v * 0.0f + 0.5f, v * -0.1f + 0.5f);
    gui_element_set_alpha(ui_id_offset(&quick_select_widgets, 0x24), 1.0f - v);
}
