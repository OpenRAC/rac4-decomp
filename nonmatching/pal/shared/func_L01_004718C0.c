/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_00477F80 declared returning a 128-bit quad.
 * src/game/00477F80.c defines it returning long; retail stores its result with sq, and with the
 * long return the conversion adds three words (SIZE 228/216).
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004718C0 nonmatching/pal/shared/func_L01_004718C0.c --diff
 */
#include "common.h"

typedef int quad __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    quad f10;
    quad f20;
    quad f30;
    u8 pad40[0x4C - 0x40];
    s16 f4C;
    u8 pad4E[2];
    s32 f50;
    f32 f54;
    f32 f58;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type1;

extern f32 func_00473AE8(f32 fparg0);
extern quad func_00477F80(quad a, quad b, long c, float d);
extern void func_L01_00471998(Type1 *self, quad *dst);

/* Advances the blend factor f54 by f58, updates the blended position f30 and flags the end of the blend. */
void func_L01_004718C0(Type1 *self) {
    Type2 *s3 = self->fAC;

    s3->f30 = func_00477F80(s3->f10, s3->f20, 0, func_00473AE8(s3->f54));
    s3->f54 += s3->f58;
    func_L01_00471998(self, &s3->f30);
    if (s3->f54 > 0.9f) {
        s3->f50 = 1;
    } else {
        s3->f50 = 0;
    }
    if (s3->f54 >= 1.0f) {
        s3->f54 = 1.0f;
        s3->f4C = 1;
    }
}
