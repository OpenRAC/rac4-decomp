#include "common.h"
#include "names/core.h"

/* Checks that encoder is a live encoder and stores the sensitivity `sensitivity`, below 256, in its activity
   state; returns 0 or an error code. */
s32 voice_set_sensitivity(u8 *encoder, u16 sensitivity) {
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
    if (sensitivity >= 0x100) {
        return 0x1968;
    }
    *(u16 *)(q + 0x18) = sensitivity;
    return 0;
}
