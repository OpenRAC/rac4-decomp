#include "common.h"
#include "names/levels.h"

/* Returns the keyboard's basic-layout flag. */
u8 mp_keyboard_get_basic_layout(void *keyboard) {
    return *(u8 *)((u8 *)keyboard + 616);
}
