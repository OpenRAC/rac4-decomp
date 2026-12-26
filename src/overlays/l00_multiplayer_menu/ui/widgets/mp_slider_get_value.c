#include "common.h"
#include "names/levels.h"

/* Returns the value. */
s32 mp_slider_get_value(void *slider) {
    return *(s32 *)((u8 *)slider + 112);
}
