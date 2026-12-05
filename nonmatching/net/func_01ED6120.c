/* Not matching yet: BYTES 111/244 (tools/try_func.py func_01ED6120 --diff). Not part of the build. */
/* cflags: -O2 -G0 */
#include "common.h"

extern s32 func_01E9E630(s32 *);
extern s32 func_01E9E798(void);
extern s32 func_01E9E8C8(s32 *, s32 *, s32, s32 *);
extern s32 func_01ED5778(void);
extern void func_01ED5FD8(void);

extern s32 D_00169CD0[];
extern s32 D_00169CD4[];
extern s32 D_00169D28[];
extern s32 D_00169D2C[];
extern s32 D_00169D30[];
extern s32 D_21D990[];

s32 func_01ED6120(void) {
    s32 req[4];
    s32 sp10 = 0;
    s32 sp14;
    s32 s1;
    s32 a2;
    s32 s0;
    s32 r;

    func_01E9E630(&sp10);
    s0 = D_00169CD0[0];
    if (s0 != 1) {
        return -0xF;
    }
    r = func_01ED5778();
    if (r != 0) {
        return r;
    }
    s1 = func_01E9E798();
    a2 = D_00169D2C[0];
    if ((a2 == s0) && (D_21D990[0] == D_00169D28[0])) {
        D_00169D2C[0] = 0;
        D_21D990[0] = 0;
        D_00169D28[0] = 0;
        req[0] = D_00169CD4[0];
        req[1] = a2;
        req[2] = (s32)&func_01ED5FD8;
        req[3] = (s32)&sp14;
        sp14 = 0;
        func_01E9E8C8(req, &sp14, a2, &D_00169D2C[0]);
        D_00169CD4[0] = 0;
        return (s1 == 0) ? 0 : -3;
    }
    if (s1 != 0) {
        D_00169D30[0] = s1;
        return -0xA;
    }
    return 0;
}
