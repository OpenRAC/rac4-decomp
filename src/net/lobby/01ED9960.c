/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 {
    u8 pad0[0x4];
    s32 f4;
} Type1;

s32 func_01ED9310(void);
s32 func_01ED9820(Type1 *, s32, s32);

/* Sends operation 2 for an open slot and sets its state to 2. Returns 0, -21 or the send error. */
s32 func_01ED9960(Type1 *slot, s32 out_id)
{
    s32 r;

    if (func_01ED9310() == 0) {
        return -0x15;
    }
    r = func_01ED9820(slot, 2, out_id);
    if (r == 0) {
        slot->f4 = 2;
    }
    return r;
}
