/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type1;

extern s32 D_00222110__pal[2];
extern vu0_q D_00224E40[];

extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

// Fills the 25 entries of D_00224E40 with func_004FF8C0 points offset (xyz) by the vector at owner->f1C + 0xF0.
void func_004285C8(Type1 *arg0)
{
    vu0_q *out = D_00224E40;
    Type2 *owner = arg0->fAC;
    s32 i;

    for (i = 0; i < 25; i++) {
        f32 a = func_004725D8(0.01f, 7.0f);
        f32 b = func_00472690();
        *out = func_004FF8C0(D_00222110__pal, a, b, func_004725D8(0.0f, 3.1415927f));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(*out) : "0"(*out), "j"(*(vu0_q *)(owner->f1C + 0xF0)));
        out++;
    }
}
