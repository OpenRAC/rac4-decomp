/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-gcse -Wa,-mips4 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 231/396 (82 words differ).
 *
 * Closest-size complete-body draft p6.c, BYTES 231/396 (82 words), main net.text only. p5.c is
 * a 392-byte typed draft. The hypothesis was to pass the context explicitly to the indirect
 * call and use the exact callee parameter types. Both retail tables assigned to +0xB0 (PAL
 * 0x16FFE0 and 0x1703D8) contain core function 0x001566BC at +0x20, and its matched definition
 * s32 func_001566BC(void *) reads self +8. The draft therefore passes self, matching the
 * untouched incoming a0. The draft also types the last call arguments to func_01EF4188 from
 * its matched definition.
 *
 * The closest sizes came from changes in the jump alignment and global address syntax, but the
 * result still moves the 0xD and 0xC branch targets to different positions, shifts delay-slot
 * loads, and uses different temporary registers. A control-flow source form which positions
 * the first shared action between the 0xC and 0xE tests would unblock further work. Future
 * exact work needs to review declarations shared with the 01EF7B14/01EF7CA8 actions and audit
 * D_0016E580 and D_0016E584 as distinct main PAL globals at 0x0016E600 and 0x0016E604.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EF76A4__pal nonmatching/pal/net/func_01EF76A4.c --diff
 */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Sub80 Sub80;
typedef struct SubB0 SubB0;

struct Sub80 {
    void **f0;
    u8 *f4;
};

struct SubB0 {
    char _p0[0x20];
    s32 (*f20)(void *);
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

extern u32 func_01EED8A4(s32, s32, s32);
extern s32 func_01EF4188(void *, u8 *, void **, s32, s32);
extern s32 func_01EF7B14(Type1 *, s32);
extern s32 func_01EF7CA8(Type1 *, s32);
extern s32 D_0016E580;
extern s32 D_0016E584;

s32 func_01EF76A4__pal(Type1 *arg0, s32 arg1) {
    Sub80 *o;
    u8 *s0;
    s32 var_a1;

    o = arg0->f80;
    s0 = o->f4;
    if (arg0->fB0->f20(arg0) == 0) {
        return 1;
    }
    if (func_01EED8A4((s32)s0, 0x11, 0xD) == 0) {
        if (func_01EED8A4((s32)s0, 0x11, 0xC) == 0) {
            if (func_01EED8A4((s32)s0, 0x11, 0xE) != 0) {
                if (arg0->fD4 != 0) {
                    var_a1 = D_0016E584;
                    goto block_b14;
                }
                return 1;
            }
            if (func_01EED8A4((s32)s0, 0x11, 0xF) != 0) {
                if (arg0->fD4 != 0) {
                    var_a1 = D_0016E580;
block_b14:
                    func_01EF7B14(arg0, var_a1);
                    return 0;
                }
                return 1;
            }
            if (func_01EED8A4((s32)s0, 0x11, 0x0) != 0 ||
                func_01EED8A4((s32)s0, 0x11, 0x1) != 0 ||
                func_01EED8A4((s32)s0, 0x11, 0x2) != 0 ||
                func_01EED8A4((s32)s0, 0x11, 0x3) != 0) {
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
