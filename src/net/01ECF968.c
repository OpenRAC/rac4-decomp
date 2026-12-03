/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00167F38[];
extern u32 D_00169B38[];
extern s32 *D_1B73D8[];
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_01EA95C0(s32*);
extern void func_01ECF810(u8 *arg0, u8 *arg1, s32 arg2);

/* Appends a record to the table at D_00167F38, filling the next free slot from the matching entries, and returns 0 (or a status code when a table is full). */
s32 func_01ECF968(u32 *arg0, char *arg1, s32 arg2) {
    u32 var_s2;
    u32 var_s3;
    u32 temp_a2;
    u32 idx;
    u32 temp_a3;
    u8 *temp_s0;
    u8 *temp_s1;

    var_s3 = 0;
    if (arg0 == NULL) {
        return 0x17;
    }
    if (arg1 == NULL) {
        return 0x17;
    }
    if (arg2 <= 0) {
        return 0x17;
    }
    {
        temp_a3 = *(u32 *)((u8 *)D_00167F38[0] + 0x110);
        if (temp_a3 >= *(u32 *)((u8 *)D_00167F38[0] + 0xF8)) {
            return 8;
        }
        {
            temp_s1 = *(u8 **)((u8 *)D_00167F38[0] + 0x16C) + temp_a3 * 0x30;
            if (temp_s1 == NULL) {
                return 0xA;
            }
            {
                *(s32 *)temp_s1 = arg2;
                *(u32 *)(temp_s1 + 4) = 0;
                func_0011AFC8(temp_s1 + 8, arg1, 0x20);
                {
                    while (var_s3 < D_00169B38[0]) {
                        temp_a2 = *(u32 *)(temp_s1 + 4);
                        if (temp_a2 >= *(u32 *)((u8 *)D_00167F38[0] + 0xFC)) {
                            return 8;
                        }
                        temp_s0 = *(u8 **)((u8 *)D_00167F38[0] + 0x168) + (D_1B73D8[0][var_s3] << 5);
                        if (temp_s0 != NULL) {
                            if (*(s32 *)(temp_s0 + 0xC) >= 0x10) {
                                var_s2 = 0;
                                if (*(s32 *)(temp_s0 + 8) != 0) {
                                    do {
                                        var_s2 += 1;
                                        func_01ECF810(temp_s1, *(u8 **)((u8 *)D_00167F38[0] + 0x16C) + *(s32 *)(temp_s0 + 0xC) * 0x30 - 0x300, *(s32 *)temp_s0);
                                    } while (var_s2 < (u32)*(s32 *)(temp_s0 + 8));
                                }
                            } else {
                                ((s32 *)*(u8 **)(temp_s1 + 0x2C))[temp_a2] = *(s32 *)temp_s0;
                                idx = *(u32 *)(temp_s1 + 4);
                                *(u32 *)(temp_s1 + 4) = idx + 1;
                                ((u8 **)*(u8 **)(temp_s1 + 0x28))[idx] = temp_s0;
                            }
                        }
                        var_s3 += 1;
                    }
                }
                *arg0 = *(u32 *)((u8 *)D_00167F38[0] + 0x110);
                *(u32 *)((u8 *)D_00167F38[0] + 0x110) += 1;
                func_01EA95C0((s32 *)D_1B73D8);
                return 0;
            }
        }
    }
}
