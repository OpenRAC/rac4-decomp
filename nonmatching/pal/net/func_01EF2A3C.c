/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 248 / disc 228.
 *
 * Best guarded draft p6.c, SIZE 248/228, native PAL main net.text only. The hypothesis was
 * that modelling the string at +0xC4 as storage within the context, with the shared diagnostic
 * declaration, would clarify the address and saved-register order. The EE-GCC version supports
 * a zero-size trailing array extension but rejects an unsized trailing array. p2 was 224 bytes
 * with the diagnostic fall-through and the wrapped-pointer test removed, but can dispatch
 * through a null object if the diagnostic returns. p6 retains an explicit return when the
 * object is null.
 *
 * Retail compares self to -0xC4 before the diagnostic, which corresponds to a wrapped interior
 * pointer and is unreachable for a valid containing object. It also continues to the direct or
 * indirect object calls after the diagnostic. func_01F0C090 has a returning path. The guarded
 * variant does not reproduce these instructions. A proven non-null object/callback
 * precondition and a defined addressing model for the diagnostic check would unblock exact
 * work. The fourth indirect call argument is a string pointer in the scratch draft, and
 * provider-level ABI still needs review. The expected diagnostic source binding is canonical
 * D_0019C670 at PAL main 0x0019C6F0.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EF2A3C__pal nonmatching/pal/net/func_01EF2A3C.c --diff
 */
#include "network_diagnostic.h"

extern char D_0019C670[];
extern s32 func_0011AB04(char *);
extern s32 func_01EEC4E8(void *, char *, s32, f32);

typedef struct Obj Obj;
typedef struct ObjVt {
    char _p0[0x10];
    void (*f10)(Obj *, s32, s32, char *, s32, s32, s32, s32, f32, f32);
} ObjVt;
struct Obj {
    ObjVt *vt;
};

typedef struct Self {
    s32 f0;
    s32 f4;
    char _p8[0x10];
    f32 f18;
    f32 f1C;
    char _p20[0x60];
    Obj **f80;
    char _p84[0x1C];
    s32 fA0;
    char _pA4[0x10];
    s32 fB4;
    s32 fB8;
    s32 fBC;
    f32 fC0;
    char text[0];
} Self;

void func_01EF2A3C__pal(Self *arg0) {
    Obj *obj;
    s32 len;
    s32 a;
    char *s;
    f32 f;

    obj = *arg0->f80;
    s = arg0->text;
    if (obj == 0) {
        func_01F0C090(D_0019C670, 0x99);
        return;
    }
    if (arg0->f0 == 0) {
        func_01F0C090(D_0019C670, 0x9A);
    }
    a = arg0->fBC;
    len = func_0011AB04(s);
    f = arg0->fC0;
    if (f > 0.0f) {
        len = func_01EEC4E8(obj, s, arg0->fB4, f);
    }
    obj->vt->f10(obj, arg0->f4, a, s, len,
                 arg0->fB4, arg0->fB8, arg0->fA0, arg0->f18, arg0->f1C);
}
