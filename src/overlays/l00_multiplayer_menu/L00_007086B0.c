#include "common.h"

extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_00708468(void *arg0, s32 arg1);
extern s32 func_L00_00719A28(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern s32 func_L00_00779B20(s32 arg0, void *arg1, s32 arg2);
extern void *D_00220D14;
extern s32 D_002233A4;
extern u8 D_002209E8;

/* Polls the multiplayer menu object until its call succeeds, then sends a reply when the flag is set. */
s32 func_L00_007086B0(s32 arg0, s32 arg1) {
    s32 buf[4];
    void *s3;
    s32 s4;
    s32 ret;
    s32 more;
    s32 t;
    s32 r;

    s3 = D_00220D14;
    s4 = *(s32 *)((u8 *)D_002233A4 + 0x64);
    ret = func_L00_00708468(buf, arg0);
    if (ret != 0) {
        do {
            more = 1;
            ret = func_L00_00779B20(s4, buf, arg1);
            if (ret == 0 && D_002209E8 != 0) {
                t = func_L00_005C9F50(0x2ED6);
                r = func_L00_00719A28(s3, t, func_L00_005C9F50(0x130E), 0x18, 0, 0, 0, 0.6f);
                if (r == 8) {
                    more = 0;
                }
            }
        } while (more == 0);
    } else {
        t = func_L00_005C9F50(0x2ED6);
        func_L00_00719A28(s3, t, func_L00_005C9F50(0x118F), 4, 0, 0, 0, 0.6f);
    }
    return ret;
}
