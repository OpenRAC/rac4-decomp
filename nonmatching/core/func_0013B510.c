/* Not matching yet: SIZE ours 280 / retail 276 (tools/try_func.py func_0013B510 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    void *f0;
    u32 f4;
    s32 f8;
    s32 fC;
} Type2;

typedef struct {
    u32 count;
} Hdr;

typedef struct {
    u8 pad0[4];
    u8 *f4;
    s32 f8;
    s32 fC;
    u8 pad10[0xC];
} Ent;

extern Ent D_1AF010[][4];
extern s32 D_00167C1C[];
extern char D_001950C8[];
extern s32 func_00126F40();
extern s32 func_00126F60(Type2 *, s32);
extern void func_00127438(void *, void *, s32, s32);
extern void func_001294F0(char *fmt, ...);

s32 func_0013B510(s32 arg0, s32 arg1)
{
    u8 *p;
    Type2 req[16];
    s32 n;
    s32 off;
    s32 v;

    p = D_1AF010[arg0][arg1].f4;
    if (D_1AF010[arg0][arg1].fC != 0 && func_00126F40(D_1AF010[arg0][arg1].fC) >= 0) {
        if (D_00167C1C[0] != 0)
            func_001294F0(D_001950C8);
        return 0;
    }
    n = ++((Hdr *)p)->count;
    off = D_1AF010[arg0][arg1].f8 + ((n & 1) << 5);
    func_00127438(p, p + 0x1F, n, arg1 * 0x1C);
    req[0].f4 = off;
    req[0].f0 = p;
    req[0].f8 = 0x20;
    req[0].fC = 0;
    v = func_00126F60(&req[0], 1);
    if (v == 0) {
        if (D_00167C1C[0] != 0)
            func_001294F0(D_001950C8);
        return 0;
    }
    D_1AF010[arg0][arg1].fC = v;
    return 1;
}
