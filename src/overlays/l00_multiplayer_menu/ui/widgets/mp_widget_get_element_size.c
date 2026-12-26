/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpWidget MpWidget;
struct MpWidget {
    char _p0[0x14];
    s32 element;
};

s32 func_0069C438(s32);

/* Zeroes both outputs, then asks for the size of the main element if there is one. */
void mp_widget_get_element_size(MpWidget *widget, s32 *width, s32 *height) {
    s32 temp_a0;

    *width = 0;
    *height = 0;
    temp_a0 = widget->element;
    if (temp_a0 != 0) {
        func_0069C438(temp_a0);
    }
}
