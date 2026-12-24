#include "common.h"

void func_L01_005ABDE8(void *object, f32 x, f32 y, f32 z);
void func_00473A88(void *object, s32 state, s32 arg);

/* Handles events 1 and 4 for the object; always reports handled. */
s32 func_L01_0050A250(void *object, s32 event)
{
    switch (event) {
        case 1:
            func_L01_005ABDE8(object, 0.0f, 15.0f, 30.0f);
            break;

        case 4:
            func_00473A88(object, 1, 0);
            break;
    }

    return 1;
}
