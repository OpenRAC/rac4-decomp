#include "common.h"

typedef struct S45E360_A {
    u8 pad0[0x18];
    s32 count;
} S45E360_A;

typedef struct S45E360_B {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xA];
} S45E360_B;

extern S45E360_A D_0023F280;
extern S45E360_B *D_00221384;

s32 func_0045E360(s32 arg0) {
    s32 ret = -1;
    s32 i;

    for (i = 0; i < D_0023F280.count; i++) {
        if (D_00221384[i].unk4 == arg0) {
            ret = i;
            break;
        }
    }
    return ret;
}
