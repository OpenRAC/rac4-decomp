/* PAL SCES_532.85 near miss. BYTES 14/212 (4 words differ).
 * First differing words at +0xAC, +0xB0, +0xB4, +0xBC.
 * The parameter order follows the current declaration of func_004767E0. The remaining instructions differ in register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004D26C8 nonmatching/pal/shared/func_L01_004D26C8.c --diff
 */
#include "common.h"

#include "vu0.h"

extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32 a, f32 b);
f32 func_004767E0(f32 *, f32 *, s32, f32, f32, f32, f32);
f32 D_L01_002220F0 = 90.0f;

// Takes the x and y differences of two vectors, derives an angle from a global, and passes the results to func_004767E0.
void func_L01_004D26C8(void *arg0) {
    u8 *ext;
    vu0_q a;
    vu0_q b;
    f32 r;
    f32 k;
    s16 kind;

    ext = *(u8 **)((u8 *)arg0 + 0xAC);
    if (*(void **)(ext + 0x20C) != NULL) {
        a = *(vu0_q *)(*(u8 **)(ext + 0x20C) + 0x10);
        b = *(vu0_q *)((u8 *)arg0 + 0x10);
        r = func_00454208(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b));
        kind = *(s16 *)((u8 *)arg0 + 0xBC);
        if (kind == 0x20C7 || kind == 0x2107) {
            k = D_L01_002220F0 * 0.017453292f;
        } else {
            k = 0.0f;
        }
        r = func_00454328(r, k);
        func_004767E0((f32 *)((u8 *)arg0 + 0xF8), (f32 *)(ext + 0x22C), 0, r, 0.00502654864f, 0.00502654864f,
                      0.251327425f);
    }
}
