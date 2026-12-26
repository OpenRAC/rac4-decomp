#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_widget_vtable[];
extern s32 gui_group_type;
void gui_anim_construct(void *, s32, void *);
void gui_anim_set_frame(void *, f32);
void *gui_group_cast(void *);
s32 gui_group_get_child_count(void *);
void *gui_group_get_child(void *, s32);
s32 gui_element_apply_anim_frame(s32, void *, f32);

// Apply `gui_anim_construct` and `gui_anim_set_frame` to an object (arg1) with the value
// arg2, recursing over the sub-objects of its `gui_group_cast` selection when the
// object supports `gui_group_type`. Returns 1 when there was an object, else 0.
s32 gui_element_apply_anim_frame(s32 param, void *object, f32 value) {
    s32 result = 0;
    u8 stack[0x70];
    if (object != 0) {
        if (((s32 (*)(void *, s32))(*(s32 *)((u8 *)(u32)*(s32 *)((u8 *)object + 8) + 0x14)))(object, gui_group_type)) {
            void *selected = gui_group_cast(object);
            s32 count = gui_group_get_child_count(selected);
            s32 i;
            for (i = 0; i < count; i++) gui_element_apply_anim_frame(param, gui_group_get_child(selected, i), value);
            if (*(s32 *)((u8 *)selected + 0x38) != -1) {
                gui_anim_construct(stack, param, selected);
                gui_anim_set_frame(stack, value);
                *(s32 **)(stack + 8) = ui_widget_vtable;
            }
        } else {
            gui_anim_construct(stack, param, object);
            gui_anim_set_frame(stack, value);
            *(s32 **)(stack + 8) = ui_widget_vtable;
        }
        result = 1;
    }
    return result;
}
