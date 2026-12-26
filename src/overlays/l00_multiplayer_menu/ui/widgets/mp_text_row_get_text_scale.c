#include "common.h"
#include "names/levels.h"
void *gui_element_find_level(s32);                       /* extern */

/* Returns the scale of the element at +0x5C, or of the main element, or 1.0 if neither exists. */
f32 mp_text_row_get_text_scale(void *widget) {
    f32 var_f0;
    void *var_v0;

    var_v0 = gui_element_find_level((*(s32 *)((u8 *)(widget) + 0x5C)));
    if ((var_v0 != NULL) || (var_v0 = gui_element_find_level((*(s32 *)((u8 *)(widget) + 0x14))), var_f0 = 1.0f, (var_v0 != NULL))) {
        var_f0 = (*(f32 *)((u8 *)(var_v0) + 0x1C));
    }
    return var_f0;
}
