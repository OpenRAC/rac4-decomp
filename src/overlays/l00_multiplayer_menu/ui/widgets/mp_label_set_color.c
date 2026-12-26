/* cflags: @ee29-01 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_0069D408(s32);

/* Stores a color override and applies it to the label element (0 keeps the state color); returns
   0 when there is no element. */
s32 mp_label_set_color(u8 *label, s32 color) {
    s32 v = *(s32 *)(label + 0x14);

    if (v != 0) {
        *(s32 *)(label + 0x5C) = color;
        if (color != 0) {
            return func_0069D408(v);
        }
        return 1;
    }
    return 0;
}
