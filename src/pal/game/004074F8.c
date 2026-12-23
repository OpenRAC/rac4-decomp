/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00507510. */
#include "common.h"

s32 func_00408260__pal(s32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 (*unk8)(s32, s32);
    s32 unkC;
    s32 (*unk10)(s32, s32, s32);
} S_ops;

typedef struct {
    u8 pad0[0xC];
    S_ops *unkC;
    u8 pad10[0x4];
    s32 unk14;
    u8 pad18[0x4];
    s32 unk1C;
    u8 pad20[0x8];
    s32 unk28;
} S;

s32 func_004074F8__pal(S *arg0, s32 arg1, s32 arg2) {
    s32 ret;

    if (arg0->unk28 == 1) {
        ret = arg0->unkC->unk8(arg0->unk1C, arg0->unk14);
        if (ret != 0) {
            return func_00408260__pal(ret);
        }
    }
    arg0->unk28 = 0;
    ret = arg0->unkC->unk10(arg0->unk1C, arg1, arg2);
    if (ret != 0) {
        return func_00408260__pal(ret);
    }
    return 0;
}
