/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpWidget MpWidget;
struct MpWidget {
    char _p0[0x14];
    s32 element;
};

s32 gui_element_set_position_mp_menu(s32);

/* If the widget has a main element, passes it to the element position setter. */
void mp_widget_set_element_position(MpWidget *widget) {
    s32 temp_a0;

    temp_a0 = widget->element;
    if (temp_a0 != 0) {
        gui_element_set_position_mp_menu(temp_a0);
    }
}
