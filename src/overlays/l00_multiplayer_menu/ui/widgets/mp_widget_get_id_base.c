#include "common.h"
#include "names/levels.h"

/* Returns the word at +0x10 of the widget. */
s32 mp_widget_get_id_base(void *widget) {
    return *(s32 *)((u8 *)widget + 16);
}
