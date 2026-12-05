/* cflags: -ffast-math */
/* PAL SCES_532.85 near miss.
 * SIZE 200/184. The compiler spills the quadword or widens its scalar components before moving them into floating-point registers.
 * Reproduce: python3 tools/check_func.py --version pal func_L05_004DD680 nonmatching/pal/l05_dark_cathedral/func_L05_004DD680.c --diff
 */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

union Pun {
    u128 q;
    f32 f;
};

extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00454328(f32, f32);

/* Turns the moby toward the object at vars+0x320 and stores the clamped step at vars+0x518. */
void func_L05_004DD680(u8 *obj) {
    u8 *vars;
    u8 *other;
    u128 self;
    u128 them;
    union Pun px;
    union Pun py;
    union Pun qx;
    union Pun qy;
    f32 hi;
    f32 lo;
    f32 angle;

    vars = *(u8 **)(obj + 0xAC);
    other = *(u8 **)(vars + 0x320);
    self = *(u128 *)(obj + 0x10);
    them = *(u128 *)(other + 0x10);
    px.q = self;
    py.q = __builtin_prot3w(self);
    qx.q = them;
    qy.q = __builtin_prot3w(them);
    hi = 1.5707963705062866f;
    lo = -hi;
    angle = func_00454370(func_00454208(qx.f - px.f, qy.f - py.f), *(f32 *)(obj + 0xF8));
    angle = angle > hi ? hi : angle;
    angle = angle < lo ? lo : angle;
    if (*(u16 *)(obj + 0x34) & 0x8000) {
        angle = -angle;
    }
    angle = func_00454328(angle, *(f32 *)(vars + 0x518));
    angle = angle > hi ? hi : angle;
    angle = angle < lo ? lo : angle;
    *(f32 *)(vars + 0x518) = angle;
}
