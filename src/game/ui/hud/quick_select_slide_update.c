#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char pad[0x88];
    f32 value;
    char pad8C[0xC];
    u32 flags;
    char tail[0x1C];
} State;
extern State quick_select[];
extern s32 quick_select_widgets;
extern s32 gui_context_current(void), ui_id_offset(s32 *, s32);
extern s32 gui_element_set_position(s32, f32, f32), gui_element_set_alpha(s32, f32);
/* Slides and fades the quick select group according to its open fraction. */
void quick_select_slide_update(void)
{
    s32 player = gui_context_current();
    f32 open = ((State *)((u32)player * 0xB8 + (u32)quick_select))->value;
    f32 closed = 1.0f - open;
    gui_element_set_position(ui_id_offset(&quick_select_widgets, 1), closed * -0.1f + 0.5f, closed * 0.0f + 0.5f);
    gui_element_set_alpha(ui_id_offset(&quick_select_widgets, 1), open);
    quick_select[player].flags |= 0x100;
}
