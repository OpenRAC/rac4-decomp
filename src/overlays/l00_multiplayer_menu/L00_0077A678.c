/* cflags: @divpad */
#include "common.h"
#include "pal/profile_001721E0.h"
extern Type4 D_00172160;

extern s32 func_L00_0077B8A0(f32 arg0);
extern f32 func_L00_0077A638(s32 arg0);
extern s32 func_0011D920(s8 *, s8 *, ...);
extern s8 D_00221908[];

typedef struct Profile {
    u8 pad0[0x15F0];
    s16 f15F0[10];
} Profile;

void func_L00_0077A678(s32 arg0, s8 *arg1)
{
    f32 value = arg0;
    s32 level = func_L00_0077B8A0(value);
    f32 base = func_L00_0077A638(level);
    f32 span = ((Profile *)&D_00172160)->f15F0[level - 1] - base;
    f32 frac;

    if (level < 10) {
        frac = (value - base) / span;
    } else {
        frac = 0.0f;
    }
    func_0011D920(arg1, D_00221908, level, (s32)(frac * 100.0f));
}
