#include "common.h"

extern s32 func_0045E038(s32);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern void func_004C5DE8(s32 *arg0, s32 arg1, s32 arg2);
extern u32 func_004C70C0(void *p, s32 a);
extern s32 func_00504F68(u32 id, s32 enabled);
extern s32 func_00505238(s32 handle, u32 value);
extern s32 func_00505328(s32 handle, u32 value);
extern s32 func_00505B20(void);
extern void *func_0054A998(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);
extern u8 D_1F87F0[];
extern u8 D_30B9D8[];

/* Set up the widgets of an entry from its kind, then colour its label and update it. */
void func_004C5BE8(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 var_s2;
    s32 var_fp;
    u8 *s4;
    u8 *s3;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;

    var_s2 = 0;
    var_fp = 0;
    s3 = D_30B9D8 + func_00505B20() * 0xB30;
    s4 = *(u8 **)(arg1 + 8);
    if (*(s32 *)(s4 + 8) == 1) {
        temp_s0 = func_004A1A60((s32 *)(arg1 + 4), 9);
        func_00505238(temp_s0, func_0045E038(*(s32 *)(s4 + 0xC)));
        func_00504F68(func_004A1A60((s32 *)(arg1 + 4), 9), 1);
        func_00504F68(func_004A1A60((s32 *)(arg1 + 4), 3), 0);
        func_00504F68(func_004A1A60((s32 *)(arg1 + 4), 2), 0);
    } else {
        u8 *s1;
        u8 *a0;

        s1 = func_0054A998(func_0054AB08(*(s32 *)(s3 + 0xB2C), *(s32 *)(s4 + 4)));
        temp_s0_2 = func_004A1A60((s32 *)(arg1 + 4), 3);
        func_00505238(temp_s0_2, func_0045E038(*(s32 *)(s1 + 8)));
        a0 = (u8 *)(*(s32 *)(s4 + 4) * 0xC + ((*(s32 *)(s3 + 0xB2C) - 1) % 20) * 0x304 + (s32)D_1F87F0);
        var_s2 = a0[9] != 0;
        if (var_s2 != 0) {
            var_fp = a0[0xA];
        }
    }
    if (arg2 == *(s32 *)(arg0 + 0x54)) {
        func_00505328(func_004A1A60((s32 *)(arg1 + 4), 3), 0x80D0D0D0);
    } else {
        temp_s0_3 = func_004A1A60((s32 *)(arg1 + 4), 3);
        func_00505328(temp_s0_3, func_004C70C0(s4, 0));
    }
    func_004C5DE8((s32 *)arg1, var_s2, var_fp);
}
