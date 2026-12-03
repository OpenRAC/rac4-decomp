/* Not matching yet: SIZE ours 288 / retail 284 (tools/try_func.py func_L00_00516990 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
typedef struct O O;
typedef struct Inner Inner;
struct Inner {
    s32 p0;
    s32 p4;
    s32 p8;
    s64 (*fC)(O *, s32, s32);
};
struct O {
    Inner *f0;
    s64 (*f4)(O *, s32, s32, s32, s32);
    s32 f8;
    s64 (*fC)(O *, s32, s32);
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s64 f30;
};

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

s64 func_L00_00516990(O *arg0, s32 arg1, s32 arg2) {
    s64 (*s1)(O *, s32, s32, s32, s32);
    s64 t1 = 1;

    if (arg0 == 0) {
        goto err6f;
    }
    if (arg0->f0 == 0) {
        goto err6f;
    }
    if (arg0->f0->fC != 0) {
        goto firstcall;
    }
err6f:
    func_L00_004F84C8(0x20, 0x69, 0x6F, 0, 0);
    return -2;
firstcall:
    s1 = arg0->f4;
    if (s1 != 0) {
        t1 = (s32)s1(arg0, 2, arg1, arg2, 0);
        if (t1 <= 0) {
            return t1;
        }
    }
    if (arg0->fC != 0) {
        goto main;
    }
    func_L00_004F84C8(0x20, 0x69, 0x6E, 0, 0);
    return -2;
main:
    t1 = arg0->f0->fC(arg0, arg1, arg2);
    if (t1 > 0) {
        arg0->f30 += t1;
    }
    if (s1 == 0) {
        return t1;
    }
    t1 = (s32)s1(arg0, 0x82, arg1, arg2, 0);
    return t1;
}
