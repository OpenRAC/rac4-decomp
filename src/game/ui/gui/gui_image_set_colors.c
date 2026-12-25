#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 ui_image_widget_set_colors(void *, s32, s32, s32, s32);
extern s32 gui_image_type;

/* If the element is an image, stores its four colors and returns 1; otherwise returns 0. */
s32 gui_image_set_colors(void *element, s32 color0, s32 color1, s32 color2, s32 color3) {
    void **ptr_struct;
    s32 (*is_type)(s32, s32);
    s32 result;

    ptr_struct = (void **)((u8 *)element + 0x8);
    is_type = (s32 (*)(s32))*(s32 *)((u8 *)*ptr_struct + 0x14);

    result = is_type((s32)element, gui_image_type);

    if (result != 0) {
        ui_image_widget_set_colors(element, color0, color1, color2, color3);
        return 1;
    }
    return 0;
}
