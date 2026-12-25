/* cflags: @ee296 -O2 -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Obj Obj;
typedef struct Self Self;
typedef struct ObjVt {
    char _p0[0x2C];
    void (*f2C)(Obj *, s32, f32, f32, f32, f32, s32, char *, s32, s32, s32, s32);
} ObjVt;
struct Obj {
    ObjVt *vt;
};

typedef void (*DrawFn)(Obj *, s32, f32, f32, f32, f32, s32, char *, s32, s32, s32, s32);

typedef struct SelfVt {
    char _p0[0x20];
    s32 (*f20)(Self *);
} SelfVt;

struct Self {
    s32 f0;
    s32 f4;
    char _p8[0x10];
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
    SelfVt *fB0;
    s32 fB4;
    s32 fB8;
    f32 fBC;
    char *fC0;
    s32 fC4;
};

extern char D_0019E800[];
s32 libc_strlen(char *);
s32 func_01EEC4E8(Obj *, char *, s32, f32);
void assert_fail(char *, s32);

/* Checks the owner object and the tag, then hands the tag's text, colours and box to the owner's draw method. */
void func_01F0BDDC__pal(Self *arg0) {
    Obj *obj;
    s32 colour;
    s32 len;
    void *fn;
    void *m;

    obj = *arg0->f80;
    if (obj == NULL) {
        assert_fail(D_0019E800, 0x61);
    }
    if (arg0->f0 == 0) {
        assert_fail(D_0019E800, 0x62);
    }
    if (arg0->fC0 == NULL) {
        return;
    }
    fn = arg0->fB0;
    fn = ((SelfVt *)fn)->f20;
    if (((s32 (*)(Self *))fn)(arg0) != 0) {
        colour = arg0->f30;
    } else {
        colour = arg0->f2C;
    }
    len = libc_strlen(arg0->fC0);
    if (arg0->fBC > 0.0f) {
        len = func_01EEC4E8(obj, arg0->fC0, arg0->fB4, arg0->fBC);
    }
    m = obj->vt;
    m = ((ObjVt *)m)->f2C;
    ((DrawFn)m)(obj, arg0->f4, arg0->f18, arg0->f1C, arg0->f24, arg0->f28,
                 arg0->fB4, arg0->fC0, len, colour, arg0->fC4, arg0->fA0);
}
