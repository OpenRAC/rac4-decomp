/* cflags: -G0 -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"

typedef struct {
    u8 b[64];
} Blob;

extern Blob D_0016F6C0;
extern Blob D_0016F700;

/* Copies the two 64-byte blocks at D_0016F6C0 and D_0016F700 into a and b and returns 0. */
s32 func_00146D1C(Blob *out_first, Blob *out_second) {
    *out_first = D_0016F6C0;
    *out_second = D_0016F700;
    return 0;
}
