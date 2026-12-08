/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* Not matched: PAL SCES_532.85.
 * Exact (check_func: MATCH), but only with func_01F00074 declared unprototyped.
 * The tail call passes three arguments, while src/net/01F00074.c defines it
 * with one, so the prototypes disagree.
 * Reproduce: python3 tools/check_func.py --version pal func_01EFFAC0 nonmatching/pal/net/func_01EFFAC0.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    char _p4[0x28];
    s32 f2C;
    s32 f30;
    char _p34[0x6C];
    s32 fA0;
    char _pA4[0xC];
    void *fB0;
    s32 fB4;
    s32 fB8;
    char fBC[0x80];
    f32 f13C;
    char _p140[0x4];
    s32 f144;
    s32 f148;
    s32 f14C;
    s32 f150;
} Type1;

extern void func_01EF382C(void *, s32, s32);
extern void func_01EFFA10(Type1 *);
extern void func_01F0C090(char *, s32);
extern s32 func_01EF308C(s32, s32, s32 *);
extern s32 func_01EF3164(void *, const u8 *, f32 *);
extern s32 func_01EF31D0(s32, s32, s32 *);
extern s32 func_01EF328C(s32, s32, s32 *);
extern s32 func_01EF339C(s32, void *, void *);
extern s32 func_01EE3A18(void *, const u8 *);
extern s32 func_0011AB04(char *);
extern char *func_01EEDCD0(char *, char *, u32);
extern s32 func_01EE394C(s32 *);
extern void func_01F00074();
extern u8 D_00170968[];
extern char D_0019DB18[];
extern char D_0019DB30[];
extern u8 D_0019DB40[];
extern char D_0019DB50[];
extern char D_0019DB58[];
extern char D_0019DB68__pal[];
extern char D_0019DB78[];
extern char D_0019DB88[];
extern char D_0019DBA0__pal[];
extern char D_0019DBB8[];
extern char D_0019DBD0[];
extern u8 D_0019DBD8[];

/* Initializes a net record: base init, ten config values, an optional name, then the tail call. */
void func_01EFFAC0(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char *name;

    func_01EF382C(arg0, arg1, arg3);
    arg0->fB0 = D_00170968;
    func_01EFFA10(arg0);
    if (arg2 == 0 || arg1 == 0) {
        func_01F0C090(D_0019DB18, 0x35);
    }
    func_01EF308C(arg0->f0, (s32)D_0019DB30, &arg0->fB4);
    func_01EF3164((void *)arg0->f0, D_0019DB40, &arg0->f13C);
    func_01EF31D0(arg0->f0, (s32)D_0019DB50, &arg0->fB8);
    func_01EF328C(arg0->f0, (s32)D_0019DB58, &arg0->f30);
    func_01EF328C(arg0->f0, (s32)D_0019DB68__pal, &arg0->f2C);
    func_01EF328C(arg0->f0, (s32)D_0019DB78, &arg0->f144);
    func_01EF328C(arg0->f0, (s32)D_0019DB88, &arg0->f148);
    func_01EF328C(arg0->f0, (s32)D_0019DBA0__pal, &arg0->f14C);
    func_01EF328C(arg0->f0, (s32)D_0019DBB8, &arg0->f150);
    func_01EF339C(arg0->f0, D_0019DBD0, &arg0->fA0);
    name = (char *)func_01EE3A18((void *)arg0->f0, D_0019DBD8);
    if (name != 0) {
        func_01EEDCD0(arg0->fBC, name, func_0011AB04(name) + 1);
    }
    func_01F00074(arg0, func_01EE394C((s32 *)arg0->f0), arg2);
}
