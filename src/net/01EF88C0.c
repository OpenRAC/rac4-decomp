/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void func_01F0C090(const char *, s32);
extern u8 D_0019D0F0[];

typedef struct Drawer Drawer;
typedef struct {
    u8 pad0[0x84];
    void (*draw)(Drawer *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32);
} DrawerVt;
struct Drawer {
    DrawerVt *vt;
};

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x20];
    s32 (*check)(Obj *);
} ObjVt;
struct Obj {
    u8 pad0[0x4];
    s32 f4;
    u8 pad8[0x80 - 0x8];
    Drawer **drawer;
    u8 pad84[0xB0 - 0x84];
    ObjVt *vt;
    u8 padB4[0x154 - 0xB4];
    s32 f154;
    s32 f158;
    s32 f15C;
    s32 f160;
    u8 pad164[0x168 - 0x164];
    f32 f168;
    s32 f16C;
};

void func_01EF88C0(Obj *obj) {
    Drawer *d;
    s32 r;
    s32 a1, a2, a3, t0, t1, t2;
    f32 x;
    DrawerVt *vt;
    s32 alpha;

    if (obj->f16C == 0) {
        return;
    }
    d = *obj->drawer;
    if (d == NULL) {
        func_01F0C090(D_0019D0F0, 0x9F);
    }
    alpha = 0xFF;
    r = obj->vt->check(obj);
    a2 = obj->f16C;
    a1 = obj->f4;
    a3 = obj->f15C;
    t0 = obj->f160;
    t1 = obj->f154;
    t2 = obj->f158;
    x = obj->f168;
    vt = d->vt;
    if (r != 0) {
        vt->draw(d, a1, a2, a3, t0, t1, t2, 1, x, x, alpha);
    } else {
        vt->draw(d, a1, a2, a3, t0, t1, t2, 0, x, x, alpha);
    }
}
