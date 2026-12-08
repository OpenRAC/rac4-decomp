/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* Not matched: PAL SCES_532.85.
 * Exact (check_func: MATCH), but only with func_01EFE4DC declared unprototyped.
 * The tail call passes three arguments, while src/net/01EFE4DC.c defines it
 * with one, so the prototypes disagree.
 * Reproduce: python3 tools/check_func.py --version pal func_01EFDF74 nonmatching/pal/net/func_01EFDF74.c --diff
 */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0xC];
    s32 f10;
    char _p14[0x8C];
    s32 fA0;
    char _pA4[0xC];
    void *fB0;
    s32 fB4;
    s32 fB8;
    char fBC[0x64];
    char f120[0x64];
    s32 f184;
    s32 f188;
    s32 f18C;
    s32 f190;
};

extern void func_01EF382C(void *, s32, s32);
extern void func_01EFDE94(u8 *arg0);
extern s32 func_01EF308C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF328C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EE3A18(void *arg0, const u8 *arg1);
extern char *func_0011A9EC(char *, char *);
extern void func_01F0C090(char *arg0, s32 arg1);
extern s32 func_01EF30EC(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern s32 func_01EE3AC0(void *arg0);
extern s32 func_01EE3960(void *arg0);
extern s32 func_01EE3AAC(void *arg0);
extern void func_01F06988(s8 *arg0);
extern s32 func_01EE394C(s32 *arg0);
extern void func_01EFE4DC();
extern u8 D_001707C8[];
extern char D_0019D980[];
extern char D_0019D990__pal[];
extern char D_0019D9A0[];
extern u8 D_0019D9B0[];
extern char D_0019D938[];
extern u8 D_0019D9D0[];
extern char D_0019D9D8__pal[];
extern char D_0019D9E8__pal[];
extern char D_0019D9F0[];

/* Initializes a net object: base init, config keys with two asserts, then the tail call. */
void func_01EFDF74(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char *s;

    func_01EF382C(arg0, arg1, arg3);
    arg0->fB0 = D_001707C8;
    func_01EFDE94((u8 *)arg0);
    func_01EF308C(arg0->f0, (s32)D_0019D980, &arg0->fB4);
    func_01EF328C(arg0->f0, (s32)D_0019D990__pal, &arg0->f184);
    func_01EF328C(arg0->f0, (s32)D_0019D9A0, &arg0->f188);
    s = (char *)func_01EE3A18((void *)arg0->f0, D_0019D9B0);
    if (s != NULL) {
        func_0011A9EC(arg0->f120, s);
    } else {
        func_01F0C090(D_0019D938, 0x48);
    }
    if (func_01EE3A18((void *)arg0->f0, D_0019D9D0) != 0) {
        arg0->fB8 = 1;
    }
    if (func_01EF30EC(arg0->f0, (s32)D_0019D9D8__pal, &arg0->f10) == 0) {
        arg0->f10 = 1;
    }
    func_01EF339C(arg0->f0, D_0019D9E8__pal, &arg0->fA0);
    if (func_01EE3AC0((void *)arg0->f0) != 0) {
        func_0011A9EC(arg0->fBC, (char *)func_01EE3AAC((void *)func_01EE3960((void *)arg0->f0)));
    }
    if (func_01EF30EC(arg0->f0, (s32)D_0019D9F0, &arg0->f190) == 0) {
        arg0->f190 = 0;
    }
    if (arg0->fBC == NULL) {
        func_01F0C090(D_0019D938, 0x69);
    }
    func_01F06988((s8 *)arg0->fBC);
    func_01EFE4DC(arg0, func_01EE394C((s32 *)arg0->f0), arg2);
}
