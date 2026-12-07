#include "common.h"

extern s32 func_0053CC88(void *arg0);
extern s32 D_0021EDD4;

/* Tests the object's flags at 0xBE against D_0021EDD4 and the float at 0x2E8 of the object returned by func_0053CC88. */
s32 func_0053F600(void *arg0, s32 arg1) {
    u8 temp_a0;
    void *temp_v0;

    if (*(s32 *)((u8 *)arg0 + 0x98) == 0) {
        return 0;
    }
    temp_v0 = (void *)func_0053CC88(arg0);
    if (temp_v0 == NULL) {
        goto ret0;
    }
    if (*(f32 *)((u8 *)temp_v0 + 0x2E8) <= 0.0f) {
        goto ret0;
    }
    if (D_0021EDD4 != 1) {
        goto ret0;
    }
    temp_a0 = *((u8 *)arg0 + 0xBE);
    if (temp_a0 & 0x18) {
        if (temp_a0 & 8) {
            if (arg1 == D_0021EDD4) {
                goto ret0;
            }
        }
        if (temp_a0 & 0x10) {
            if (arg1 == 0) {
                goto ret0;
            }
        }
    }
    return 1;
ret0:
    return 0;
}
