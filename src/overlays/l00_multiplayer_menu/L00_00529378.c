/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004ED578. */
#include "common.h"

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} OS;

extern s32 func_L00_00536A58(OS *, u8 **);
extern s32 func_L00_005263A8(void *);
extern s32 func_L00_00526738(s32, u8 *, u8 *, void *, s32);
extern void *func_L00_004FACD8(s32);
extern void func_L00_004FAD28(void *);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void func_0011A518(void *, s32, s32);

s32 func_L00_00529378(s32 type, u8 *m, u32 m_len, u8 *sigret, u32 *siglen, void *rsa) {
    OS sig;
    s32 i, j, ret = 0;
    u8 *p, *s;

    sig.type = 4;
    sig.length = m_len;
    sig.data = m;

    i = func_L00_00536A58(&sig, 0);
    j = func_L00_005263A8(rsa);
    if ((i - 1) > j) {
        func_L00_004F84C8(4, 0x80, 0x6F, 0, 0);
        return 0;
    }
    s = func_L00_004FACD8((u32)j + 1);
    if (s == 0) {
        func_L00_004F84C8(4, 0x80, 0x21, 0, 0);
        return 0;
    }
    p = s;
    func_L00_00536A58(&sig, &p);
    i = func_L00_00526738(i, s, sigret, rsa, 1);
    if (i > 0) {
        *siglen = i;
        ret = 1;
    }
    func_0011A518(s, 0, (u32)j + 1);
    func_L00_004FAD28(s);
    return ret;
}
