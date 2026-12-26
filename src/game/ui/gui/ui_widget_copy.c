#include "common.h"
#include "names/game.h"

/* Copies the byte at +4 of src to dst and returns 1. */
s32 ui_widget_copy(u8 *dst, u8 *src) {
    *(u8 *)(dst + 4) = *(u8 *)(src + 4);
    return 1;
}
