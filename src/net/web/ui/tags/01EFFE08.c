/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct ObjVt {
    char _p0[0x1C];
    void (*f1C)(Obj *, s32, s32, s32, s32, f32, f32, f32, f32, f32,
                s32, char *, s32, s32, s32, s32, s32);
} ObjVt;
struct Obj {
    ObjVt *vt;
};

typedef struct Vt2 Vt2;
struct Vt2 {
    char _p0[0x20];
    s32 (*f20)(void *);
};

typedef struct Self Self;
struct Self {
    s32 f0;
    s32 f4;
    s32 f8;
    char _pC[0xC];
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
    s32 f30;
    char _p34[0x4C];
    Obj **f80;
    char _p84[0x1C];
    s32 fA0;
    char _pA4[0xC];
    Vt2 *fB0;
    s32 fB4;
    s32 fB8;
    char _pBC[0x80];
    f32 f13C;
    char _p140[0x4];
    s32 f144;
    s32 f148;
    s32 f14C;
    s32 f150;
};

extern s32 D_0019DA98[];
extern s32 libc_strlen(u8 *);
extern s32 func_01EEC4E8(Obj *, char *, s32, f32);
extern void assert_fail(char *, s32);

/* Draws the widget's text at +0xBC, shrunk to fit the width at +0x13C, using one of two color
   sets depending on the widget's focus test. */
void func_01EFFE08(Self *arg0) {
    Obj *obj;
    char *buf;
    s32 len;
    f32 f;
    s32 a2;
    s32 a3;
    s32 a4;

    obj = *arg0->f80;
    buf = (char *)arg0 + 0xBC;
    if (obj == 0) {
        assert_fail((char *)D_0019DA98, 0x80);
    }
    if (arg0->f0 == 0) {
        assert_fail((char *)D_0019DA98, 0x81);
    }
    len = libc_strlen((u8 *)buf);
    f = arg0->f13C;
    if (f > 0.0f) {
        len = func_01EEC4E8(obj, buf, arg0->fB4, f);
    }
    if (arg0->fB0->f20(arg0) != 0) {
        a3 = arg0->f148;
        a2 = arg0->f14C;
        a4 = arg0->f150;
    } else {
        a3 = arg0->f30;
        a2 = arg0->f2C;
        a4 = arg0->f144;
    }
    obj->vt->f1C(obj, arg0->f4, a2, a3, a4,
                 arg0->f18, arg0->f1C, arg0->f20, arg0->f24, arg0->f28,
                 arg0->f8, buf, len,
                 arg0->fB4, arg0->fB8, arg0->fA0, 1);
}
