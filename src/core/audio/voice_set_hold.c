#include "common.h"
#include "names/core.h"

/* Checks that encoder is a live encoder and stores the hold time hold in its activity state;
   returns 0 or an error code. */
s32 voice_set_hold(u8 *encoder, u16 hold) {
    u8 *p;
    u8 *q;

    if (encoder == 0 || *(s64 *)encoder != 0xFACE) {
        return 0x17D4;
    }
    if (encoder[0x18] != 0xA) {
        return 0x17DE;
    }
    p = *(u8 **)(encoder + 0x1C);
    q = *(u8 **)(p + 0x4C);
    *(u16 *)(q + 0x1A) = hold;
    return 0;
}
