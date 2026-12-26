#include "common.h"
#include "names/game.h"

/* Zeroes the words at offsets 0xC and 0x8 of the object. */
void vo_buf_reset(void *arg0) {
    ((volatile s32 *)arg0)[3] = 0;
    ((volatile s32 *)arg0)[2] = 0;
}
