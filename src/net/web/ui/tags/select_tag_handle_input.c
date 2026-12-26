/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_input_get_action(s32, s32, s32);
extern s32 ui_focus_move(void *arg0, u8 *arg1, void **arg2, s32 arg3, s32 arg4);
extern void select_tag_jump_to_next_initial(void *p, u32 delta);
extern s32 select_tag_step_selection(void *p, u32 delta);
extern u32 select_tag_next_step;
extern u32 select_tag_previous_step;

typedef struct {
    u8 pad0[0x20];
    s32 (*accepts_input)(void *, s32);
} UiWidgetVtable;

typedef struct {
    void **renderer;
    u8 *input;
} UiWidgetContext;

typedef struct {
    s32 element;
    u8 pad4[0x7C];
    UiWidgetContext *context;
    u8 pad84[0x2C];
    UiWidgetVtable *vtable;
    u8 padB4[0x20];
    s32 group_selection;
} SelectTag;

/* Input handler of the list widget: shoulder-style buttons step through its items, direction
   buttons move the focus. Returns 0 when the input was consumed, otherwise 1. */
s32 select_tag_handle_input(SelectTag *widget, s32 page) {
    s32 (*accepts_input)(void *, s32);
    u8 *input;

    accepts_input = widget->vtable->accepts_input;
    input = widget->context->input;
    if (accepts_input(widget, page) != 0) {
        if (web_input_get_action((s32)input, 0x11, 0xD) != 0) {
            select_tag_step_selection(widget, select_tag_next_step);
            return 0;
        }
        if (web_input_get_action((s32)input, 0x11, 0xC) != 0) {
            select_tag_step_selection(widget, select_tag_previous_step);
            return 0;
        }
        if (web_input_get_action((s32)input, 0x11, 0xE) != 0) {
            if (widget->group_selection != 0) {
                select_tag_jump_to_next_initial(widget, select_tag_previous_step);
                return 0;
            }
            return 1;
        }
        if (web_input_get_action((s32)input, 0x11, 0xF) != 0) {
            if (widget->group_selection != 0) {
                select_tag_jump_to_next_initial(widget, select_tag_next_step);
                return 0;
            }
            return 1;
        }
        if (web_input_get_action((s32)input, 0x11, 0) != 0 ||
            web_input_get_action((s32)input, 0x11, 1) != 0 ||
            web_input_get_action((s32)input, 0x11, 2) != 0 ||
            web_input_get_action((s32)input, 0x11, 3) != 0) {
            return ui_focus_move(widget, input, widget->context->renderer, widget->element, page) == 0;
        }
    }
    return 1;
}
