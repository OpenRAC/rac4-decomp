/* cflags: @divpad */
#include "common.h"
#include "pal/profile_001721E0.h"

extern s32 func_L00_00780C80(f32 arg0);
extern f32 func_L00_0077FA18(s32 arg0);
extern s32 func_0011D920(s8 *, s8 *, ...);
extern s8 D_L00_002219F8[];

typedef struct Profile {
    u8 pad0[0x15F0];
    s16 f15F0[10];
} Profile;

void func_L00_0077FA58(s32 arg0, s8 *arg1)
{
    f32 value = arg0;
    s32 level = func_L00_00780C80(value);
    f32 base = func_L00_0077FA18(level);
    f32 span = ((Profile *)&D_001721E0)->f15F0[level - 1] - base;
    f32 frac;

    if (level < 10) {
        frac = (value - base) / span;
    } else {
        frac = 0.0f;
    }
    func_0011D920(arg1, D_L00_002219F8, level, (s32)(frac * 100.0f));
}
