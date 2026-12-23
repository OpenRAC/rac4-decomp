/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern vu0_q D_00229BC0;
extern vu0_q D_00239760;
extern s32 D_001D2244[];
extern void func_00472798(vu0_q *, f32, f32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, s32, s32);

static __inline__ void add(vu0_q *d, vu0_q *a, vu0_q *b) {
    vu0_q vb = *b;
    vu0_q va = *a;
    *d = vu0_add_xyz(va, vb);
}
static __inline__ vu0_q scale(vu0_q v, s32 bits) {
    vu0_q r;
    vu0_q f;
    __asm__("qmtc2 %2, %1\n\tvmulx.xyz %0, %0, %1x" : "=j"(r), "=&j"(f) : "r"(bits), "0"(v));
    return r;
}

/* Turns an offset into a random point around the centre (the default one when none is given); when the way there is blocked, moves it three quarters of the way to the other point instead. */
void func_004DFFA0(vu0_q *v, vu0_q *centre) {
    vu0_q *c = centre ? centre : &D_00229BC0;
    func_00472798(v, 0.5f, 6.0f);
    add(v, v, c);
    if (func_00441088(c, v, 0x82, D_001D2244[0], 0) != 0) {
        vu0_q d = *c;
        vu0_q delta = vu0_sub_xyz(D_00239760, d);
        *v = delta;
        *v = scale(*v, 0x3F400000);
        add(v, v, c);
    }
}
