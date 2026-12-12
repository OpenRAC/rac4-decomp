/* Not matching yet: exact only with -fvolatile-global, which makes every global access volatile; CONTRIBUTING.md allows no volatile (left out of #259). Not part of the build. */
/* cflags: @ee29 -O2 -G0 -fvolatile-global */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 *f10;
} Ctrl;

extern Ctrl D_1A5C90;
extern u8 D_1A5CC0[];

extern s32 func_00127CC0(s32, s8);
extern void func_00127CF0(s32);
extern s32 func_0012D420();
extern void func_0012D470();

s32 func_00128008(s8 *arg0, s32 arg1)
{
    s32 var_s4;
    s32 var_s2;
    s32 var_s1;
    s8 *var_s0;
    u8 *var_a0;
    u8 *temp_a2;
    s32 temp_s6;

    var_s4 = 0;
    var_s2 = arg1;
    var_s1 = 0;
    var_s0 = arg0;
    if (D_1A5C90.fC == 0) {
        temp_s6 = func_0012D420();
        temp_a2 = (u8 *)((u32)D_1A5CC0 | 0x20000000);
        D_1A5C90.fC = 1;
        D_1A5C90.f10 = temp_a2;
        var_a0 = temp_a2 + 0xC;
        for (;;) {
            var_s2 -= 1;
            if (var_s2 == -1)
                break;
            if (*var_s0 == 0xA) {
                *var_a0 = 0xD;
                var_s1 += 1;
                var_a0 += 1;
                if (var_s1 >= 0x100)
                    break;
            }
            *var_a0 = (u8)*var_s0;
            var_s1 += 1;
            var_s0 += 1;
            var_a0 += 1;
            var_s4 += 1;
            if (var_s1 >= 0x100)
                break;
        }
        D_1A5C90.f4 = var_s1 + 0xC;
        *(s16 *)temp_a2 = (s16)D_1A5C90.f4;
        if (func_00127CC0(D_1A5C90.f0, (s8)temp_a2[7]) < 0) {
            D_1A5C90.fC = 0;
            if (temp_s6 != 0)
                func_0012D470();
            return -1;
        }
        while (D_1A5C90.fC != 0)
            func_00127CF0(D_1A5C90.f0);
        if (temp_s6 != 0)
            func_0012D470();
        return var_s4;
    }
    return -1;
}
