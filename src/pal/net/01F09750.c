/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
typedef struct { s32 f0, f4, f8, fC, f10, f14; } Type2;
typedef struct {
    u8 pad[0x8B84];
    s32 f8B84;
    s32 f8B88;
    s32 f8B8C;
    Type2 f8B90;
    Type2 f8BA8;
} Type1;
static inline void reset(Type2 *p) {
    p->f4 = 0;
    p->fC = 0;
    p->f10 = 0;
    p->f14 = -1;
}
// Resets the timing fields and the two trailing sub-records.
void func_01F09750(Type1 *a0) {
    a0->f8B88 = 0;
    a0->f8B84 = 500;
    a0->f8B8C = 0;
    reset(&a0->f8B90);
    reset(&a0->f8BA8);
}
