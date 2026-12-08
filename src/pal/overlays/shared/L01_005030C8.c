#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

extern f32 func_004725D8(f32, f32);
extern s32 func_L01_00501170(s32, s32);

/* Returns {0, y, z, 0} from two func_004725D8 ranges, y and z negated by the bits func_L01_00501170 returns. */
Vec4 func_L01_005030C8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Vec4 v;
    f32 a;
    f32 b;
    f32 t;
    s32 flags;

    a = func_004725D8(0.08726646f, 0.2617994f);
    b = func_004725D8(0.17453292f, 1.0471976f);
    v.x = 0.0f;
    v.y = a;
    v.z = b;
    v.w = 0.0f;
    flags = (*(f32 *)(vars + 0x194) < v.x) | ((*(f32 *)(vars + 0x198) < v.x) << 1);
    flags = func_L01_00501170(4, flags);
    t = v.y;
    if (flags & 1) {
        t = -t;
    }
    v.y = t;
    t = v.z;
    if (flags & 2) {
        t = -t;
    }
    v.z = t;
    return v;
}
