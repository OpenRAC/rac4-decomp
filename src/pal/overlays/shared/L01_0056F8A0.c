#include "common.h"

typedef int u128 __attribute__((mode(TI)));
typedef void *(*Hook)(u8 *);

extern s32 func_0045D6C0(s32);
extern Hook *func_0046DD08(s32, s32, s32);

s32 func_L01_0056F8A0(u8 *arg0, u8 *arg1, s32 arg2) {
    Hook *h;
    u8 *obj;
    u8 n;

    if (arg0 == NULL) {
        return 1;
    }
    if (arg1 == NULL) {
        return 1;
    }
    h = func_0046DD08(func_0045D6C0(*(s16 *)(arg1 + 0xBC)), 0xE, 0x1C);
    if (h == NULL || *h == NULL) {
        return 0;
    }
    obj = (*h)(arg1);
    if (obj == NULL) {
        return 0;
    }
    if (obj[0x13] != 0) {
        return 1;
    }
    if (arg0[0x1E2] == 0 && arg2 == 0) {
        return 0;
    }
    arg0[0x1E2]--;
    obj[0x13] = 1;
    *(u128 *)(arg0 + 0x1D0) = *(u128 *)(arg1 + 0x10);
    if (arg2 == 0) {
        *(s32 *)(arg0 + 0x1F4) = *(f32 *)(arg0 + 0x1F0) * 50.0f;
    }
    return 1;
}
