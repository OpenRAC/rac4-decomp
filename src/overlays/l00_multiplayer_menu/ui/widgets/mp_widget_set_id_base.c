#include "common.h"
#include "names/levels.h"

/* Stores the word at +0x10 of the widget. */
void mp_widget_set_id_base(void *widget, s32 id_base) {
    *(s32 *)((u8 *)widget + 16) = id_base;
}
