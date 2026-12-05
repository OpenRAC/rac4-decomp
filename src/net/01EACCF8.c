/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void *func_0011A370(u8 *, u8 *, s32);
extern s32 func_01EA9828(u8 *arg0, s32 arg1);

/* Writes a short header into a stack buffer, copies the payload, and reports the length in *arg2. */
s32 func_01EACCF8(void *arg0, u32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6, void *arg7, u32 arg_sp0) {
    u8 buf[0x200];
    s32 *sp200 = arg2;
    u8 *var_s0 = buf;
    u8 *temp_a0;
    s32 var_s2;
    s32 temp_s1 = arg3 & 0xFF;
    s32 temp_s3 = arg5 & 0xFF;
    s32 temp_a2;
    s32 temp_a3;
    s32 flag;

    if ((u32)((temp_s1 + 0xF5) & 0xFF) >= 2 && temp_s1 != 0xE && temp_s1 != 0xD && temp_s1 != 4 && temp_s1 != 5 && temp_s1 != 6) {
        return 2;
    }
    {
        *var_s0 = (u8)temp_s1;
        var_s0 += 1;
        flag = temp_s3;
        if (arg4 != 0) {
            flag = temp_s3 | 0x80;
        }
        *var_s0 = (u8)flag;
        var_s0 += 1;
        var_s2 = 2;
        if (arg4 != 0) {
            temp_a0 = var_s0;
            var_s0 += 2;
            var_s2 = 4;
            func_01EA9828(temp_a0, arg4 & 0xFFFF);
        }
        temp_a0 = var_s0;
        var_s0 += temp_s3;
        func_0011A370(temp_a0, arg6, temp_s3);
        var_s2 += temp_s3;
        if (temp_s1 == 0xB) {
            if (arg7 == NULL) {
                return 2;
            }
            if (arg_sp0 == 0) {
                return 2;
            }
            if (arg_sp0 >= 2) {
                temp_a0 = var_s0;
                var_s0 += 2;
                var_s2 += 2;
                func_01EA9828(temp_a0, arg_sp0 & 0xFFFF);
            }
            temp_a2 = arg_sp0 * 2;
            temp_a3 = var_s2 + temp_a2;
            if ((u32)temp_a3 >= arg1) {
                return 2;
            }
            var_s2 = temp_a3;
            func_0011A370(var_s0, arg7, temp_a2);
        }
        if (arg1 < (u32)var_s2 || arg0 == NULL) {
            return 2;
        }
        func_0011A370(arg0, buf, var_s2);
        *sp200 = var_s2;
        return 0;
    }
}
