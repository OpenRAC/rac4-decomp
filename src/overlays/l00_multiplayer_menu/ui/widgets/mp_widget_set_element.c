#include "common.h"
#include "names/levels.h"

/* Stores the main element handle of the widget. */
void mp_widget_set_element(void *widget, s32 element) {
    *(s32 *)((u8 *)widget + 20) = element;
}
