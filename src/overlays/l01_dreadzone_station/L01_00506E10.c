#include "common.h"

extern void func_00473A88(void *, u8, s32);
extern void func_L01_005ABDE8(void *, f32, f32, f32);

/* Dispatches actions one and four and returns success. */
s32 func_L01_00506E10(void *obj, s32 action)
{
    switch (action) {
    case 1:
        func_L01_005ABDE8(obj, 0.0f, 15.0f, 30.0f);
        break;
    case 4:
        func_00473A88(obj, 1, 0);
        break;
    }
    return 1;
}
