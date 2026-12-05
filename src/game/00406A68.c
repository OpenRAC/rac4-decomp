/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_00403330(s32 arg0, s32 arg1, u32 arg2);
extern s32 func_004074A8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);

/* Writes up to arg1 bytes into the buffer described at arg0, wrapping at its size, and updates its fill count; returns 0 or an error code. */
s32 func_00406A68(u8 *arg0, s32 arg1, u32 *arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6, s32 arg7) {
    u32 sp0;
    u32 *sp4;
    s32 sp8;
    u32 temp_s7;
    u32 temp_fp;
    u32 temp_s1;
    u32 temp_s2;
    u32 temp_s3;
    u32 temp_s5;
    u32 temp_s6;
    s32 var_s4;
    s32 var_v0;
    u32 var_v1;

    temp_s7 = arg4;
    temp_fp = arg5;
    sp4 = arg2;
    *arg2 = 0;
    sp0 = 0;
    sp8 = arg7;
    temp_s2 = *(u32 *)(arg0 + 0x6C);
    temp_s1 = *(u32 *)(arg0 + 0x74);
    if (*(s32 *)(arg0 + 0x64) == 2) {
        var_v0 = 0x218;
        if (arg3 < temp_fp) {
            return var_v0;
        }
        return func_004074A8(arg0 + 0x10, *(s32 *)(arg0 + 0x48), *(s32 *)(arg0 + 0x58), arg1, (s32)sp4, (s32)temp_s7, (s32)temp_fp, arg7);
    }
    temp_s6 = temp_s2 + temp_fp;
    if (temp_s6 < temp_s1) {
        func_00403330(*(s32 *)(arg0 + 0x70) + temp_s2, temp_s7, temp_fp);
        *(u32 *)(arg0 + 0x6C) = *(u32 *)(arg0 + 0x6C) + temp_fp;
        return 0;
    }
    temp_s5 = (temp_s6 / temp_s1) * temp_s1;
    var_v0 = 0x218;
    if (arg3 < temp_s5) {
        return var_v0;
    }
    var_s4 = arg1;
    sp0 = 0;
    temp_s3 = temp_s7;
    if (temp_s2 != 0) {
        temp_s3 = *(u32 *)(arg0 + 0x70);
        func_00403330(temp_s3 + temp_s2, temp_s7, temp_s1 - temp_s2);
        var_v0 = func_004074A8(arg0 + 0x10, *(s32 *)(arg0 + 0x48), *(s32 *)(arg0 + 0x58), var_s4, (s32)&sp0, (s32)temp_s3, (s32)temp_s1, sp8);
        if (var_v0 != 0) {
            return var_v0;
        }
        var_v1 = sp0;
        var_s4 += var_v1;
        *sp4 = var_v1;
        temp_s3 = temp_s7 + temp_s1 - temp_s2;
    } else {
        var_v1 = 0;
    }
    if (var_v1 < temp_s5) {
        var_v0 = func_004074A8(arg0 + 0x10, *(s32 *)(arg0 + 0x48), *(s32 *)(arg0 + 0x58), var_s4, (s32)&sp0, (s32)temp_s3, (s32)(temp_s5 - var_v1), sp8);
        if (var_v0 != 0) {
            return var_v0;
        }
        *sp4 = *sp4 + sp0;
    }
    if (temp_s5 < temp_s6) {
        temp_s2 = temp_s6 - temp_s5;
        func_00403330(*(s32 *)(arg0 + 0x70), temp_s7 + temp_fp - temp_s2, temp_s2);
        *(u32 *)(arg0 + 0x6C) = temp_s2;
    } else {
        *(u32 *)(arg0 + 0x6C) = 0;
    }
    return 0;
}
