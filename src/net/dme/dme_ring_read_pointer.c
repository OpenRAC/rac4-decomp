/* cflags: @ee296 -O2 -G0 -fno-schedule-insns */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0, f4, f8, fC, f10; } Obj;

extern s32 func_01EA71C8(void *object, s32 *out);

/* Points out at the first readable byte of the ring. Returns 0, 2 for a null argument or 0xC8
   when the ring is empty. */
s32 dme_ring_read_pointer(Obj *ring, s32 *out) {
    s32 used = 0;
    s32 status;

    if (ring == 0) {
        return 2;
    }
    if (out == 0) {
        return 2;
    }
    status = func_01EA71C8(ring, &used);
    if (status != 0) {
        return status;
    }
    if (used != 0) {
        *out = ring->f10 + ring->f0;
    } else {
        return 0xC8;
    }
    return 0;
}
