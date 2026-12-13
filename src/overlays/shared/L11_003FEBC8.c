/* cflags: -ffast-math */
#include "common.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern s32 D_0021DDB8;
extern s32 D_0022249C;
extern s32 func_L11_003FEB88(void);
extern void func_004493E8(void *, void (*)(void *), void *);
s32 D_00220EA0 = 0;
s32 D_00220EA4 = 0;

/* Clamps the object's weight to 0..1 and links it into this frame's list, registering the list walker once per frame. */
void func_L11_003FEBC8(s32 a0)
{
    s32 p = *(s32 *)(a0 + 172);

    *(f32 *)(p + 96) = MAX(0.0f, MIN(1.0f, *(f32 *)(p + 96)));
    if (D_0021DDB8 != D_00220EA4) {
        D_00220EA4 = D_0021DDB8;
        D_00220EA0 = a0;
        *(s32 *)(p + 100) = 0;
        func_004493E8(&D_0022249C, (void (*)(void *))func_L11_003FEB88, 0);
    } else {
        *(s32 *)(p + 100) = D_00220EA0;
        D_00220EA0 = a0;
    }
}
