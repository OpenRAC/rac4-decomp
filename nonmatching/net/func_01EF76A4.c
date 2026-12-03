/* Not matching yet: SIZE ours 392 / retail 396 (tools/try_func.py func_01EF76A4 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -fno-gcse -Wa,-mips4 */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Sub80 Sub80;
typedef struct SubB0 SubB0;

struct Sub80 {
    s32 f0;
    s32 f4;
};

struct SubB0 {
    char _p0[0x20];
    s32 (*f20)();
};

struct Type1 {
    s32 f0;
    char _p4[0x7C];
    Sub80 *f80;
    char _p84[0x2C];
    SubB0 *fB0;
    char _pB4[0x20];
    s32 fD4;
};

extern s32 func_01EED8A4(s32, s32, s32);
extern s32 func_01EF4188(void *, s32, s32, s32, void *);
extern s32 func_01EF7B14(Type1 *, s32);
extern s32 func_01EF7CA8(Type1 *, s32);
extern s32 D_0016E580;
extern s32 D_0016E584;

s32 func_01EF76A4(Type1 *arg0, s32 arg1) {
    Sub80 *o;
    s32 s0;
    s32 var_a1;

    o = arg0->f80;
    s0 = o->f4;
    if (arg0->fB0->f20() == 0) {
        return 1;
    }
    if (func_01EED8A4(s0, 0x11, 0xD) == 0) {
        if (func_01EED8A4(s0, 0x11, 0xC) == 0) {
            if (func_01EED8A4(s0, 0x11, 0xE) != 0) {
                if (arg0->fD4 != 0) {
                    var_a1 = D_0016E584;
                    goto block_b14;
                }
                return 1;
            }
            if (func_01EED8A4(s0, 0x11, 0xF) != 0) {
                if (arg0->fD4 != 0) {
                    var_a1 = D_0016E580;
block_b14:
                    func_01EF7B14(arg0, var_a1);
                    return 0;
                }
                return 1;
            }
            if (func_01EED8A4(s0, 0x11, 0x0) != 0 ||
                func_01EED8A4(s0, 0x11, 0x1) != 0 ||
                func_01EED8A4(s0, 0x11, 0x2) != 0 ||
                func_01EED8A4(s0, 0x11, 0x3) != 0) {
                o = arg0->f80;
                return func_01EF4188(arg0, s0, o->f0, arg0->f0, arg1) == 0;
            }
            return 1;
        }
        var_a1 = D_0016E584;
        goto block_ca8;
    }
    var_a1 = D_0016E580;
block_ca8:
    func_01EF7CA8(arg0, var_a1);
    return 0;
}
