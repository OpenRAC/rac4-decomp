#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* If the object supports `gui_image_type` (checked with the method at +0x14 of its +8 table), call `ui_image_widget_set_texture` with the object and arg1, clear the halfword at +0x52, and return 1; otherwise return 0. */
extern void ui_image_widget_set_texture(void *arg0, s32 arg1);
extern s32 gui_image_type;

/* If the element is an image, selects its image by number (`ui_image_widget_set_texture`), clears the halfword
   at +0x52 and returns 1; otherwise returns 0. */
s32 gui_image_set_image_index(void *element, s32 image_index) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_image_type) != 0) {
        ui_image_widget_set_texture(element, image_index);
        *(s16 *)(object + 0x52) = 0;
        return 1;
    }
    return 0;
}
