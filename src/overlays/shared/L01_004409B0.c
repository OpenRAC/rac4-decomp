/* cflags: -mno-split-addresses */
#include "common.h"

extern f32 func_L00_005E6118(f32, f32);

typedef struct {
    f32 f0;
} Type2;

extern Type2 D_00221558;
extern Type2 D_00221560;
extern f32 D_0022155C[];
extern f32 D_00221564[];

typedef struct {
    u8 pad0[0x60];
    f32 f60[4];
    f32 f70[4];
    f32 f80[4];
} Type1;

// Ticks four timers: adds each delta, and on expiry restarts it with two scaled values.
void func_L01_004409B0(u8 *arg0) {
    Type1 *s = *(Type1 **)(arg0 + 0xAC);
    s32 i;

    for (i = 0; i < 4; i++) {
        s->f70[i] += s->f80[i];
        if (s->f70[i] >= 1.0f) {
            s->f70[i] = 0.0f;
            s->f80[i] = func_L00_005E6118(D_00221558.f0, D_0022155C[0]) * 0.016666668f;
            s->f60[i] = func_L00_005E6118(D_00221560.f0, D_00221564[0]);
        }
    }
}
