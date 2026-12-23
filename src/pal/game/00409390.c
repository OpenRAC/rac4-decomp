/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005093A8. */
#include "common.h"

extern void func_00410468(void *);
extern void func_00410478(void *);
extern s32 func_0040F138(u8 *, s32, void *);
extern s32 func_0040F0C0__pal(void *);
extern s32 func_0040A600(s32);
struct S;

typedef struct {
    u8 data[12];
} N;

typedef struct S {
    u32 len;
    u8 pad4[8];
    N mod;
    N exp;
    s32 (*op)(N *, N *, N *, N *, void *);
} S;

extern s32 func_0040F2D0(void *, u32, u32, u32 *, u8 *);

s32 func_00409390__pal(S *key, u8 *out, u32 *outlen, u32 outmax, u8 *in, void *ctx) {
    N b;
    N a;
    s32 err;

    func_00410468(&a);
    func_00410468(&b);
    do {
        *outlen = key->len;
        if (*outlen > outmax) {
            err = 10;
            break;
        }
        if ((err = func_0040F138(in, key->len, &b)) != 0) {
            break;
        }
        if ((err = key->op(&b, &key->exp, &key->mod, &a, ctx)) != 0) {
            break;
        }
        err = func_0040F2D0(&a, (func_0040F0C0__pal(&key->mod) + 7) / 8, outmax, outlen, out);
    } while (0);
    func_00410478(&b);
    func_00410478(&a);
    if (err == 0) {
        return 0;
    }
    return func_0040A600(err);
}
