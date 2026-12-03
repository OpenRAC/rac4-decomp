/* Not matching yet: BYTES 26/412 (tools/try_func.py func_01EC3028 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *f0; s32 f1; s32 f2; s32 f3; } Type2;
extern s32 func_0011AB04(u8 *);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_00126F40(s32);
extern s32 func_00126F60(Type2 *, s32);
extern s32 func_0012C2B0(s32 a0, s32 a1, s32 a2);
extern s32 func_0012C330(s32 arg0);
extern s32 func_0012CBE0(s32, s32, char *, u32 *);
extern char D_00169580[];
extern char D_00169B35[];

s32 func_01EC3028(u8 *arg0, u8 *arg1, u32 *arg2) {
    Type2 t;
    char buf[0x100];
    char *b = buf;
    u32 sp110;
    s32 len;
    s32 sz;
    s32 asz;
    s32 h;
    s32 ret;
    char *p;

    sp110 = 0;
    *arg2 = 0;
    if (arg1 != 0) {
        len = func_0011AB04(arg0) + func_0011AB04(arg1) + 2;
        if (len >= 0xFB) {
            return 0;
        }
        func_0011AFC8(b, (char *)arg0, 0xFB);
        p = b + func_0011AB04(arg0);
        *p = 0;
        p++;
        func_0011AFC8(p, (char *)arg1, 0xFB);
        p += func_0011AB04(arg1);
    } else {
        len = func_0011AB04(arg0) + 1;
        if (len >= 0xFB) {
            return 0;
        }
        func_0011AFC8(b, (char *)arg0, 0xFB);
        p = b + func_0011AB04(arg0);
    }
    *p = 0;
    p = D_00169580;
    h = func_0012C2B0(0, (sz = (s32)(D_00169B35 - p), asz = (sz + 0xF) & ~0xF), 0);
    if (h == 0) {
        return 0;
    }
    t.f0 = p;
    t.f2 = asz;
    t.f1 = h;
    t.f3 = 0;
    ret = func_00126F60(&t, 1);
    if (ret != 0) {
        while (func_00126F40(ret) >= 0) {
        }
        func_0012CBE0(h, len, b, &sp110);
        *arg2 = sp110 >> 8;
    }
    func_0012C330(h);
    return 0;
}
