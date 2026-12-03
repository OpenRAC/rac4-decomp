/* Not matching yet: SIZE ours 360 / retail 344 (tools/try_func.py func_00162540 --diff). Not part of the build. */
#include "common.h"

extern void func_0011A370(u8 *dst, u8 *src, s32 n);
extern s32 func_00161638(s32 a, s32 b);
extern s32 func_00161970(void);
extern s32 func_00162CA0(void *request, s32 param_a, s32 param_b, s32 param_c);

extern u8 D_00172160[];
extern s32 D_0021DF60[];
extern s32 D_2120D8[];
extern u8 D_21B2B0[];
extern s32 D_0021E0D4;
extern s32 D_0021E0A4;
extern s32 D_0021E09C;

void func_00162540(s32 *arg0) {
    s32 s4;
    s32 s0;
    s32 s3;
    s32 a2;
    s32 x;
    s32 r;
    s16 sp0;
    u8 *s2;

    if (arg0 == NULL)
        return;
    if (D_00172160[0x265] == 0)
        return;
    arg0[3] = 0;
    x = D_2120D8[0];
    arg0[0] = x;
    if (x == 1) {
        s0 = (D_0021DF60[0] == 0x1E);
        s4 = arg0[1];
        a2 = D_0021E0D4;
        if (s0 != -1) {
            if (a2 < 0x20) {
                s3 = -1;
                s2 = D_21B2B0;
                do {
                    sp0 = 0;
                    r = func_00161970();
                    if (r != 0) {
                        a2 = D_0021E0D4;
                        r = func_00162CA0((void *)D_0021E0A4, r,
                                          a2 + (s32)s2, (s32)&sp0);
                        D_0021E09C = sp0;
                        if (sp0 != 0)
                            D_0021E0D4 = D_0021E0D4 + r;
                    }
                    s0--;
                    if (s0 == -1)
                        break;
                    a2 = D_0021E0D4;
                } while (a2 < 0x20);
            }
        }
        a2 = D_0021E0D4;
        if (a2 < 0x20) {
            D_00172160[0x225] = 1;
            return;
        }
        func_0011A370((u8 *)s4, D_21B2B0, D_0021E0D4);
        arg0[3] = D_0021E0D4;
        D_00172160[0x225] = 1;
        D_0021E0D4 = 0;
        return;
    }
    arg0[3] = func_00161638(arg0[1], arg0[2]);
}
