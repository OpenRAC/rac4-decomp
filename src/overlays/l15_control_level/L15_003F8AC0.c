/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"

typedef struct Type2 {
    u8 pad0[0x64];
    f32 f64;
    u8 pad68[0x4];
    f32 f6C;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type2 *fAC;
} Type1;

extern f32 math_ease_cosine(f32 value);

// Sets the z of f10 to fAC->f6C - 5.5 * `math_ease_cosine`(fAC->f64) (x, y and w are kept).
void func_L15_003F8AC0(Type1 *obj)
{
    Type2 *data = obj->fAC;
    f32 z = data->f6C + math_ease_cosine(data->f64) * -5.5f;
    vu0_q pos = obj->f10;
    vu0_q depth;

    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, $vf0, %1x"
            : "+j"(pos), "=&j"(depth)
            : "r"((s64)*(s32 *)&z));
    obj->f10 = pos;
}
