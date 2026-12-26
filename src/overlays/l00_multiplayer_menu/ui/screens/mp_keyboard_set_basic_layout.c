#include "common.h"
#include "names/levels.h"

/* Sets the keyboard's flag that forces the basic key layout when it opens. */
void mp_keyboard_set_basic_layout(void *keyboard, s8 enabled) {
    *(s8 *)((u8 *)keyboard + 616) = enabled;
}
