/* Not matching yet: SIZE ours 380 / retail 420 (tools/try_func.py func_01ED4038 --diff). Not part of the build. */
#include "common.h"

s32 func_01ED4038(u8 *arg0) {
    s32 *var_v0_2;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a1;
    u32 temp_t2;
    u32 temp_v1_3;
    u32 var_a1;
    u32 var_a1_2;
    u32 var_a3;
    u32 var_t2;
    s32 var_v0;
    u32 temp_a0_3;
    u32 temp_t4;
    u32 temp_v1;
    u32 var_a2;
    u32 var_a3_2;
    u32 var_t6;
    u8 *temp_t0;
    u8 *temp_t3;
    u8 *temp_v0;
    u8 *temp_v1_2;

    var_t6 = 0;
    var_t2 = 0;
    var_v0 = 0;
    if (arg0 != 0) {
        temp_t4 = *(u32 *)arg0;
        var_a2 = temp_t4 & 0x1FFFFFFF;
        var_v0 = 0;
        var_a3 = temp_t4 & 0x3F;
        if (*(u32 *)(arg0 + 8) != 0) {
            temp_a1 = var_a3 << 9;
            temp_t3 = arg0 + 0x10;
            temp_t0 = arg0 + 0xC;
            if (*(u32 *)(temp_t3 + temp_a1) != 0) {
                if (!(*(u32 *)(temp_t0 + temp_a1) & 0x20000000)) {
                    goto block_6;
                }
                goto block_17;
            }
block_6:
            var_a1 = var_a3;
loop_7:
            var_a1 = (var_a1 + 1) & 0x3F;
            temp_a0 = var_a1 << 9;
            if (var_a1 != var_a3) {
                if ((*(u32 *)(temp_t3 + temp_a0) != 0) &&
                    (var_v0_2 = (s32 *)(temp_t0 + temp_a0),
                     ((*(u32 *)(temp_t0 + temp_a0) & 0x20000000) != 0))) {
                } else {
                    goto loop_7;
                }
            } else {
                var_v0_2 = (s32 *)(temp_t0 + temp_a0);
            }
            temp_a0_2 = *var_v0_2;
            temp_v1 = temp_a0_2 & 0x1FFFFFFF;
            var_a2 = temp_v1;
            if (temp_t4 < temp_v1) {
                *(u32 *)arg0 = temp_v1;
                var_a3 = temp_a0_2 & 0x3F;
block_17:
                var_a1_2 = var_a3;
                var_a3_2 = 0;
loop_18:
                temp_v0 = arg0 + (var_a1_2 << 9);
                temp_v1_2 = temp_v0 + 0xC;
                temp_a0_3 = *(u32 *)temp_v1_2;
                if (temp_a0_3 & 0x20000000) {
                    var_t6 = temp_a0_3;
                    var_t2 = *(u32 *)(temp_v1_2 + 4);
                    var_a2 = var_t6 & 0x1FFFFFFF;
                    goto block_29;
                }
                if (var_t2 == 0) {
                    var_t2 = 0;
                    goto block_30;
                }
                temp_v1_3 = *(u32 *)(temp_v1_2 + 4);
                if ((temp_v1_3 == 0) || (var_a2 != (temp_a0_3 & 0x1FFFFFFF))) {
                    var_t2 = 0;
                    goto block_30;
                }
                var_t2 += temp_v1_3;
                if (!(temp_a0_3 & 0x40000000)) {
block_29:
                    var_a2 += 1;
block_30:
                    var_a3_2 += 1;
                    var_a1_2 = (var_a1_2 + 1) & 0x3F;
                    if (var_a3_2 < 0x40) {
                        goto loop_18;
                    }
                }
                temp_t2 = ((var_a3_2 ^ 0x40) == 0) ? 0 : var_t2;
                if (temp_t2 != 0) {
                    *(u32 *)arg0 = var_t6;
                }
                var_v0 = temp_t2;
                return var_v0;
            }
            return 0;
        }
    }
    return var_v0;
}
