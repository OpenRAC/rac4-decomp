#include "common.h"
#include "names/core.h"

/* Checks that encoder is a live encoder and writes its activity flag to active_out; returns 0 or an error
   code. */
s32 voice_get_activity(u8 *encoder, u16 *active_out) {
    u8 *p;
    u8 *q;

    if (active_out == 0) {
        return 0x181A;
    }
    if (encoder == 0 || *(s64 *)encoder != 0xFACE) {
        return 0x17D4;
    }
    if (encoder[0x18] != 0xA) {
        return 0x17DE;
    }
    p = *(u8 **)(encoder + 0x1C);
    q = *(u8 **)(p + 0x4C);
    *active_out = *(u16 *)(q + 0x1C);
    return 0;
}
