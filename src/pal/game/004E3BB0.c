/* cflags: @divpad -ffast-math */
#include "common.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern f32 D_002373F0[];
extern f32 D_00221E0C__pal;
extern f32 D_00221E10__pal[];
extern void func_004E3A68(void);

// Sets the three values of D_00221E10 to 6, 4 and 2 times D_00221E0C, scaled by
// 0.62 / D_002373F0 clamped to [1, 4] (or by 1 when arg0 is set), then calls
// func_004E3A68.
void func_004E3BB0(s32 arg0)
{
    f32 scale = 0.62f / D_002373F0[0];
    f32 base;

    scale = MIN(MAX(scale, 1.0f), 4.0f);
    if (arg0 != 0) {
        scale = 1.0f;
    }
    base = D_00221E0C__pal;
    D_00221E10__pal[0] = base * (scale * 6.0f);
    D_00221E10__pal[1] = base * (scale * 4.0f);
    D_00221E10__pal[2] = (base + base) * scale;
    func_004E3A68();
}
