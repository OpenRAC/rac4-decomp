/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

extern s32 *D_00169548;
extern u8 *D_001681A0;

extern s32 func_01EA95C0(s32 *arg0);
extern s32 func_01EC4630(s32 a, s32 b);
extern void func_01EC4DF0(u8 *arg0);
extern s32 func_01EC51F8(u32 i);
extern s32 func_01EC5248(u32 i);

void func_01EC5070(s32 arg0, s32 arg1) {
    s32 *v = (s32 *)func_01EC5248(arg0);
    s32 *p;
    u32 i;

    if (v != 0) {
        if (func_01EC51F8(arg0) != 0) {
            func_01EC4630(arg0, arg1);
        }
        i = 0;
        p = (s32 *)((u8 *)v + 0x94);
        do {
            func_01EC4DF0((u8 *)*p);
            i++;
            p++;
        } while (i < 2);
        if (v[0x38 / 4] != 0) {
            func_01EA95C0(&v[0x38 / 4]);
        }
        if (D_00169548[arg0] != 0) {
            func_01EA95C0(&D_00169548[arg0]);
        }
        if (D_001681A0 != 0) {
            (*(void (**)(s32))(D_001681A0 + 0x5C))(arg0 & 0x7FFFFFFF);
        }
    }
}
