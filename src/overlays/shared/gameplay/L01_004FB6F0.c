#include "common.h"
#include "names/levels.h"
void frame_queue_push();                        /* extern */

/* Calls a shared routine, clears byte 0x97 of the private data and returns 1. */
s32 func_L01_004FB6F0(s32 arg0, void *vars) {
    frame_queue_push();
    (*(s8 *)((u8 *)(vars) + 0x97)) = 0;
    return 1;
}
