/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x14];
    s32 f14;
};

s32 func_0069C438(s32);

/* Zeroes both outputs, then asks for the size of the main element if there is one. */
void mp_widget_get_element_size(Type1 *widget, s32 *width, s32 *height) {
    s32 temp_a0;

    *width = 0;
    *height = 0;
    temp_a0 = widget->f14;
    if (temp_a0 != 0) {
        func_0069C438(temp_a0);
    }
}
