/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EA1858(s32 *a0, void *a1);
extern s32 func_01EA42D8(s32);
extern s32 func_01EA57B8(void);
extern s32 func_01EA57F8(void);
extern s32 func_01EA9D98(void *arg0);
extern s32 *D_00167EFC[];
extern s32 D_00167F00[];
extern s32 D_00167F04[];

/* Records arg0 as the active entry, or reports the state through arg1 and returns a code. */
s32 func_01E9DE38(s32 *arg0, s32 *arg1) {
    s32 s1;
    s32 temp_s0;
    s32 v0;

    *(s32 *)((u8 *)D_00167EFC[0] + 0x24) = 0;
    if (arg1 == 0) {
        return 0x17;
    }
    arg1[1] = 0x12;
    arg1[0] = 1;
    if (arg0 == 0) {
        arg1[1] = 0x17;
        return 0x17;
    }
    s1 = arg0[0];
    if (s1 != 1) {
        arg1[1] = 0x26;
        return 0x17;
    }
    if (D_00167F04[0] != 0) {
        D_00167F04[0] += 1;
        arg1[1] = 0;
        return 0;
    }
    if (*(s32 *)((u8 *)D_00167EFC[0] + 0x24) != 0 || func_01EA9D98((u8 *)D_00167EFC[0] + 0x28) != 0) {
        arg1[1] = 0x2B;
        return 0x2B;
    }
    *(s32 *)((u8 *)D_00167EFC[0] + 0x24) = s1;
    D_00167F00[0] = s1;
    v0 = func_01EA42D8(func_01EA57B8());
    if (v0 != 0) {
        return v0;
    }
    temp_s0 = func_01EA1858(arg0, arg1);
    v0 = func_01EA42D8(func_01EA57F8());
    if (v0 != 0) {
        return v0;
    }
    if (temp_s0 != 0) {
        D_00167F04[0] = s1;
        D_00167F00[0] = 0;
        return temp_s0;
    }
    D_00167F04[0] = s1;
    D_00167F00[0] = s1;
    return v0;
}
