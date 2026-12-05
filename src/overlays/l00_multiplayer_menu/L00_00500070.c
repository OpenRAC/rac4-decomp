/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C4270). */
typedef struct {
    char _p0[0x38];
    void *(*f38)(u8 *);
    s32 (*f3C)(void *, void *);
} Type2;
typedef struct {
    char _p0[8];
    Type2 *f8;
} Type3;
extern void func_L00_004F84C8(s32, s32, s32, void *, s32);
extern void *func_L00_00508028(void *);
extern void func_L00_00508240(void *);
extern s32 func_L00_005081E0(void *, void *);
extern void func_L00_00508338(void *);

void *func_L00_00500070(Type3 *ctx, u8 *p, s32 len, void **a) {
    s32 i, n;
    void *ret;
    void *obj;

    i = ctx->f8->f3C(0, 0);
    if (len % i != 0) {
        func_L00_004F84C8(0x14, 0xA2, 0x97, 0, 0);
        return 0;
    }
    if (a == 0 || *a == 0) {
        ret = func_L00_00508028(0);
    } else {
        ret = *a;
        func_L00_00508240(ret);
    }
    for (n = 0; n < len; n += i) {
        obj = ctx->f8->f38(p);
        p += i;
        if (obj != 0 && func_L00_005081E0(ret, obj) == 0) {
            func_L00_004F84C8(0x14, 0xA2, 0x21, 0, 0);
            if (a != 0 && *a != 0) {
                goto fail;
            }
            goto err;
        }
    }
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    func_L00_00508338(ret);
fail:
    return 0;
}
