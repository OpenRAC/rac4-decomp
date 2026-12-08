/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* Not matched: PAL SCES_532.85.
 * Exact (check_func: MATCH), but only with func_01EF794C and func_01EF7DAC declared unprototyped.
 * They get one more argument here than src/net/01EF794C.c (one) and
 * src/net/01EF7DAC.c (two) define, so the prototypes disagree.
 * Reproduce: python3 tools/check_func.py --version pal func_01EF748C nonmatching/pal/net/func_01EF748C.c --diff
 */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0xC];
    s32 f10;
    char _p14[0x18];
    s32 f2C;
    s32 f30;
    char _p34[0x6C];
    s32 fA0;
    char _pA4[0xC];
    void *fB0;
    s32 fB4;
    s32 fB8;
    f32 fBC;
    char _pC0[0x14];
    s32 fD4;
    s32 fD8;
    s32 fDC;
    s32 fE0;
    s32 fE4;
    s32 fE8;
    s32 fEC;
};

void func_01EF382C(void *, s32, s32);
void func_01EF73F0(void *);
s32 func_01EF308C(s32 arg0, s32 arg1, s32 *arg2);
s32 func_01EF3164(void *arg0, const u8 *arg1, f32 *arg2);
s32 func_01EF31D0(s32 arg0, s32 arg1, s32 *arg2);
s32 func_01EF328C(s32 arg0, s32 arg1, s32 *arg2);
s32 func_01EF30EC(s32 arg0, s32 arg1, s32 *arg2);
s32 func_01EF339C(s32 a, void *b, void *out);
s32 func_01EF794C();
s32 func_01EE394C(s32 *arg0);
void func_01EF7DAC();
extern s32 D_001703D8[];
extern u8 D_0019CF78[];
extern u8 D_0019CF88[];
extern u8 D_0019CF98[];
extern u8 D_0019CFA0[];
extern u8 D_0019CFB0[];
extern u8 D_0019CFC0[];
extern u8 D_0019CFD0[];
extern u8 D_0019CFE8[];
extern u8 D_0019CFF8[];
extern u8 D_0019D010__pal[];
extern u8 D_0019D020[];
extern u8 D_0019D038[];
extern u8 D_0019D050__pal[];
extern u8 D_0019D060[];
extern u8 D_0019D068__pal[];
extern u8 D_0019D080[];

/* Runs func_01EF382C and func_01EF73F0 on arg0, reads named values from the list at arg0->f0 into its fields (writing defaults when some lookups fail), then calls func_01EF794C and func_01EF7DAC. */
void func_01EF748C(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_01EF382C(arg0, arg1, arg3);
    arg0->fB0 = D_001703D8;
    func_01EF73F0(arg0);
    func_01EF308C(arg0->f0, (s32)D_0019CF78, &arg0->fB4);
    func_01EF3164((void *)arg0->f0, D_0019CF88, &arg0->fBC);
    func_01EF31D0(arg0->f0, (s32)D_0019CF98, &arg0->fB8);
    func_01EF328C(arg0->f0, (s32)D_0019CFA0, &arg0->f30);
    func_01EF328C(arg0->f0, (s32)D_0019CFB0, &arg0->f2C);
    func_01EF328C(arg0->f0, (s32)D_0019CFC0, &arg0->fD8);
    func_01EF328C(arg0->f0, (s32)D_0019CFD0, &arg0->fDC);
    func_01EF328C(arg0->f0, (s32)D_0019CFE8, &arg0->f30);
    func_01EF328C(arg0->f0, (s32)D_0019CFF8, &arg0->fE4);
    func_01EF328C(arg0->f0, (s32)D_0019D010__pal, &arg0->f2C);
    func_01EF328C(arg0->f0, (s32)D_0019D020, &arg0->fE0);
    func_01EF30EC(arg0->f0, (s32)D_0019D038, &arg0->fD4);
    if (func_01EF30EC(arg0->f0, (s32)D_0019D050__pal, &arg0->f10) == 0) {
        arg0->f10 = 1;
    }
    func_01EF339C(arg0->f0, D_0019D060, &arg0->fA0);
    func_01EF794C(arg0, arg1);
    if (func_01EF30EC(arg0->f0, (s32)D_0019D068__pal, &arg0->fE8) == 0) {
        arg0->fE8 = 0;
    }
    if (func_01EF30EC(arg0->f0, (s32)D_0019D080, &arg0->fEC) == 0) {
        arg0->fEC = 0;
    }
    func_01EF7DAC(arg0, func_01EE394C((s32 *)arg0->f0), arg2);
}
