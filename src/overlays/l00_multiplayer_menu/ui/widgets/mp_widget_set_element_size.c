/* Invoke the helper with the word at object offset 0x14 when that word is nonzero. */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x14];
    s32 f14;
};

s32 func_L00_0069DA50(s32);

/* If the widget has a main element, passes it to the element size setter. */
void mp_widget_set_element_size(Type1 *widget) {
    s32 temp_a0;

    temp_a0 = widget->f14;
    if (temp_a0 != 0) {
        func_L00_0069DA50(temp_a0);
    }
}
