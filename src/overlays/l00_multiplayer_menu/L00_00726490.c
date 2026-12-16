#include "common.h"

typedef struct Vt {
    u8 pad0[0x44];
    s32 (*f44)(void *);
    u8 pad48[0x8C - 0x48];
    s32 (*f8C)(void *);
    s32 (*f90)(void *);
    s32 (*f94)(void *);
    u8 pad98[0xA8 - 0x98];
    s32 (*fA8)(void *);
    u8 padAC[0xB4 - 0xAC];
    s32 (*fB4)(void *);
} Vt;

typedef struct {
    u8 pad0[0x58];
    Vt *vt;
} Elem;

typedef struct {
    u8 pad0[0xB0];
    Elem *fB0[4];
    Elem *fC0;
    Elem *fC4;
    u8 padC8[0x230 - 0xC8];
    s32 f230;
    u8 pad234[0x240 - 0x234];
    s32 f240;
    u8 pad244[0x26C - 0x244];
    s32 f26C[0x42];
    s32 f374[1];
} Obj;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Entry;

typedef struct {
    u8 pad0[0x5C];
    void *f5C;
} Glob;

extern Glob *D_002233A4;
extern void *D_00220D14;
extern char D_00220EC0[];

extern void func_0011D920(char *, char *, ...);
extern s32 func_0011AB04(char *);
extern char *func_0045E038(s32);
extern void func_L00_00726B18(void);
extern void func_L00_00726DD8(Obj *);
extern void func_L00_00764958(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3);
extern s32 func_L00_00726AA8(Obj *);
extern s32 func_L00_00726890(Obj *, s32);
extern s32 func_L00_0071B550(Obj *, s32);
extern s32 func_L00_00719A28(void *, char *, char *, s32, s32, s32, s32, f32);
extern s32 func_L00_00719B80(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern void func_L00_007274E0(Obj *, s32);
extern s32 func_L00_007647B0(s32);
extern Entry *func_L00_00776D08(void *, char *);
extern void func_L00_00727220(Obj *, s32);
extern void func_L00_0071BA48(Obj *, u32);

s32 func_L00_00726490(Obj *o, s32 key) {
    char name[0x10];
    char msg[0xF0];
    void *list;
    Elem *e;
    s32 a;
    s32 b;
    s32 c;
    s32 fl;
    s32 i;
    s32 id;
    s32 id5;
    char *fmt;
    Entry *p;
    s32 ok;
    char *nm;
    char *ms;
    void *w;

    list = D_002233A4->f5C;
    func_L00_00726B18();
    func_L00_00726DD8(o);
    {
        s32 a1;
        s32 b1;
        s32 c1;
        s32 fl1;
        e = o->fC4;
        a1 = e->vt->f90(e);
        e = o->fC4;
        b1 = e->vt->f8C(e);
        e = o->fC4;
        c1 = e->vt->f94(e);
        fl1 = o->f240;
        func_L00_00764958(a1, b1, c1, fl1 | 0xA, fl1 | 0xB, fl1 | 0x9, fl1 | 0x8, fl1 | 0x6);
    }
    {
        s32 a2;
        s32 b2;
        s32 c2;
        s32 fl2;
        e = o->fC0;
        a2 = e->vt->f90(e);
        e = o->fC0;
        b2 = e->vt->f8C(e);
        e = o->fC0;
        c2 = e->vt->f94(e);
        fl2 = o->f240;
        func_L00_00764958(a2, b2, c2, fl2 | 0x1B, fl2 | 0x1C, fl2 | 0x1A, fl2 | 0x19, fl2 | 0x17);
    }
    if (func_L00_00726AA8(o) != 0) {
        return 1;
    }
    if (func_L00_00726890(o, key) != 0) {
        return 1;
    }
    if (func_L00_0071B550(o, key) != 0) {
        return 1;
    }
    if (key != 7) {
        goto tail;
    }
    {
        switch (o->f230) {
        case 4:
            e = o->fC0;
            i = e->vt->fA8(e);
            if (i >= 0) {
                id = o->f26C[i];
                if (id >= 0) {
                    fmt = func_0045E038(0x1B76);
                    e = o->fC0;
                    func_0011D920(name, fmt, e->vt->fB4(e));
                    if (func_L00_00719A28(D_00220D14, name, D_00220EC0, 3, 0, 0, 0, 0.6f) == 1) {
                        func_L00_007274E0(o, id);
                    }
                }
            }
            break;
        case 5:
            func_L00_007647B0(0xAD);
            e = o->fC4;
            i = e->vt->fA8(e);
            if (i >= 0) {
                if (i == 0) {
                    void *d = D_00220D14;
                    name[0] = 0;
                    if (func_L00_00719B80(d, D_00220EC0, name, 0, 0xF, 0, 0, 0, 1) != 2) {
                        if (func_0011AB04(name) != 0) {
                            nm = name;
                            p = func_L00_00776D08(list, nm);
                            if (p != 0) {
                                id5 = p->f18;
                            }
                            ok = 0;
                            if (p != 0) {
                                ok = p->f18 >= 0;
                            }
                            if ((u8)ok) {
                                func_L00_00727220(o, id5);
                            } else {
                                ms = msg;
                                func_0011D920(ms, func_0045E038(0x1175), nm);
                                w = D_00220D14;
                                func_L00_00719A28(w, func_0045E038(0xFDE), ms, 4, 0, 0, 0, 0.6f);
                            }
                        }
                    }
                } else {
                    s32 k = o->f374[i];
                    if (k >= 0) {
                        func_L00_00727220(o, k);
                    }
                }
            }
            break;
        default:
            goto tail;
        }
        return 1;
    }
tail:
    i = o->f230;
    if (i != -1) {
        e = o->fB0[i];
        func_L00_0071BA48(o, e->vt->f44(e));
    } else {
        func_L00_0071BA48(o, -1);
    }
    return 0;
}
