#include "common.h"

typedef struct Item Item;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Item *, s32, s32, s32, s32);
} ItemVt;

typedef struct {
    u8 pad0[0xBC];
    s16 fBC;
} Owner;

struct Item {
    u8 pad0[0x14];
    ItemVt *f14;
    u8 pad18[0x3AA - 0x18];
    s16 f3AA;
    u8 pad3AC[0x1EA4 - 0x3AC];
    u8 *f1EA4;
    u8 pad1EA8[0x25CC - 0x1EA8];
    s32 f25CC;
    u8 pad25D0[0x2EF0 - 0x25D0];
    Owner *f2EF0;
};

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Slot;

typedef struct {
    u8 pad0[0xB8];
    Owner *fB8;
} Link;

typedef struct {
    u8 pad0[0x68];
    s32 f68;
    Slot *f6C;
    Link *f70;
    u8 pad74[0x78 - 0x74];
    f32 f78;
    u8 pad7C[0xB0 - 0x7C];
    Item *fB0;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0xAC - 0x31];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Obj;

extern s32 func_0044FE60(Obj *);
extern void func_L01_0043B938(Obj *);
extern void func_L01_0043BB38(Obj *);
extern void func_L01_00591BD8(Obj *, s32, s32);
extern s32 func_L01_005A4648(Obj *);
extern s32 func_L01_005A4680(Obj *);
extern u8 *D_00222794;
extern Item *D_00362C78[];

static inline s32 first_time(Obj *o) {
    if ((o->fBE ^ 1) & 1) {
        o->fBE |= 1;
        return 1;
    }
    return 0;
}

void func_L02_0044F2B0(Obj *o) {
    Vars *v;

    if (o->f20 == 0) {
        func_L01_0043B938(o);
    }
    v = o->fAC;
    switch (o->f20) {
    case 1:
        if (first_time(o)) {
            func_L01_005A4680(o);
            o->f30 = 0;
            v->f6C->f18 = 1;
        }
        if (func_0044FE60(o) != 0) {
            func_L01_00591BD8(o, 2, -1);
            if (v->f70->fB8 != 0 && v->f70->fB8->fBC == 0x23F7) {
                Item **p = D_00362C78;
                Item *it = *p;
                s32 i;

                for (i = 0; i < 10; i++) {
                    if (it != 0 && it->f2EF0 == v->f70->fB8) {
                        v->fB0 = it;
                    }
                    it = *++p;
                }
            }
        }
        break;
    case 2:
        if (first_time(o)) {
            func_L01_005A4648(o);
            v->f6C->f18 = 1;
        }
        if (v->fB0 != 0) {
            v->fB0->f3AA = 2;
        }
        if (func_0044FE60(o) == 0) {
            func_L01_00591BD8(o, 4, -1);
        } else {
            v->f78 += 0.03f;
            if (v->f78 >= 1.0f) {
                v->f78 = 1.0f;
                func_L01_00591BD8(o, 3, -1);
            }
        }
        func_L01_0043BB38(o);
        break;
    case 3:
        if (first_time(o)) {
            func_L01_005A4648(o);
            v->f6C->f18 = 0;
        }
        if (v->fB0 != 0) {
            v->fB0->f3AA = 2;
        }
        if (func_0044FE60(o) == 0) {
            func_L01_00591BD8(o, 4, -1);
            if (v->fB0 != 0) {
                v->fB0->f1EA4 = D_00222794 + (v->f68 << 8);
                v->fB0->f14->f3C(v->fB0, 0x23, 1, 0, 1);
            }
        }
        func_L01_0043BB38(o);
        break;
    case 4:
        if (first_time(o)) {
            func_L01_005A4648(o);
            v->f6C->f18 = 1;
        }
        if (v->fB0 != 0) {
            v->fB0->f3AA = 2;
        }
        if (func_0044FE60(o) != 0) {
            func_L01_00591BD8(o, 2, -1);
        } else {
            if (v->fB0 != 0) {
                if (v->fB0->f25CC == 0x23) {
                    goto done;
                }
                if (v->fB0->f25CC == 0x24) {
                    goto done;
                }
            }
            v->f78 -= 0.03f;
            if (v->f78 <= 0.0f) {
                v->f78 = 0.0f;
                func_L01_00591BD8(o, 1, -1);
                v->fB0 = 0;
            }
        }
    done:
        func_L01_0043BB38(o);
        break;
    }
}
