#include "common.h"
#include "names/levels.h"

/* Returns the word at +0x9C. */
s32 mp_screen_get_page_id(void *screen) {
    return *(s32 *)((u8 *)screen + 156);
}
