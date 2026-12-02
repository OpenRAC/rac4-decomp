/* Not matching yet: BYTES 9/500 (tools/try_func.py func_L00_00545CB0 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    u8 *f8;
    s32 fC;
    s64 f10;
} Type1;

extern void func_0011A370(u8 *, u8 *, s32);
extern void func_004FAD28(void *);
extern void func_005362F8(void *);
extern void func_L00_004F84C8(int, int, int, int, int);
extern void *func_L00_004FACD8(unsigned int);
extern s32 func_L00_00535C18(u8 **pp, s64 *len, s32 *tagOut, s32 *classOut, s64 remain);
extern Type1 *func_L00_00534998(Type1 **a, u8 **pp, s64 length);
extern void *func_L00_00536270(void);
extern u64 D_004A3818[];

Type1 *func_L00_00545CB0(Type1 **a, u8 **pp, s64 length, s64 mask) {
    Type1 *ret;
    u8 *p;
    u8 *s;
    s64 len;
    s32 tag;
    s32 xclass;
    s32 inf;
    s32 err;

    ret = 0;
    p = *pp;
    inf = func_L00_00535C18(&p, &len, &tag, &xclass, length);
    if ((inf & 0x80) || length - (p - *pp) < len) {
        err = 0x65;
        goto fail;
    }
    if (tag >= 0x20) {
            err = 0x87;
            goto fail;
        }
        if (!(mask & D_004A3818[tag])) {
            err = 0x96;
            goto fail;
        }
        if (tag == 3) {
            return func_L00_00534998(a, pp, length);
        }
        if (a == 0 || *a == 0) {
            ret = func_L00_00536270();
            if (ret == 0) {
                return 0;
            }
        } else {
            ret = *a;
        }
        if (len != 0) {
            s = func_L00_004FACD8((s32)len + 1);
            err = 0x21;
            if (s == 0) {
                goto fail;
            }
            func_0011A370(s, p, (s32)len);
            s[(s32)len] = 0;
            p += len;
        } else {
            s = 0;
        }
        if (ret->f8 != 0) {
            func_004FAD28(ret->f8);
        }
        ret->f0 = (s32)len;
        ret->f8 = s;
        ret->f4 = tag;
        if (a != 0) {
            *a = ret;
        }
        *pp = p;
        return ret;
fail:
    func_L00_004F84C8(0xD, 0x86, err, 0, 0);
    if (ret != 0 && (a == 0 || *a != ret)) {
        func_005362F8(ret);
    }
    return 0;
}
