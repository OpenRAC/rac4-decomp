#include "common.h"
#include "names/levels.h"

/* Returns the word at +0xA0. */
s32 mp_screen_get_back_page(void *screen) {
    return *(s32 *)((u8 *)screen + 160);
}
