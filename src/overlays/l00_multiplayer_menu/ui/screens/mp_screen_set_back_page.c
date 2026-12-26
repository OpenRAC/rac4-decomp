#include "common.h"
#include "names/levels.h"

/* Stores `arg1` at +0xA0. */
void mp_screen_set_back_page(void *screen, s32 arg1) {
    *(s32 *)((u8 *)screen + 160) = arg1;
}
