/* cflags: @divpad -ffast-math */
#include "common.h"

extern void func_L00_005BCE30(f32);

// Clamp a/b to [-1, 1] and pass it to func_L00_005BCE30.
void func_L00_0058FCA0(f32 a, f32 b) {
    f32 r = a / b;
    r = r < 1.0f ? r : 1.0f;
    r = r > -1.0f ? r : -1.0f;
    func_L00_005BCE30(r);
}
