#include "common.h"
#include "names/levels.h"

/* Stores `arg1` at +0xA4. */
void mp_screen_set_previous_page(void *screen, s32 arg1) {
    *(s32 *)((u8 *)screen + 164) = arg1;
}
