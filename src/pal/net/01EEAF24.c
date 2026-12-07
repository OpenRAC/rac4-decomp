/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Obj Obj;
typedef struct Sub Sub;
typedef struct X X;
typedef struct Req Req;

typedef struct { char _p0[0x34]; void (*f34)(Sub *, s32); } SubVt;
struct Sub { char _p0[8]; SubVt *vt; };
typedef struct { char _p0[0x10]; void (*f10)(X *, s32, char *); } XVt;
struct X { XVt *vt; };
typedef struct { char _p0[0xC]; void (*fC)(Obj *, Req *, X *, s32); } ObjVt;

struct Obj {
    ObjVt *vt;
    char _p4[4];
    char f8[0x10];
    s32 f18;
    s32 f1C;
    Sub *f20;
    char *f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    char f34[0x624];
    char f658[0x40];
    char f698[0x8004];
    s32 f869C;
    s32 f86A0;
    char _p86A4[8];
    char f86AC[0x408];
    s32 f8AB4;
    char _p8AB8[4];
    X *f8ABC;
    s32 f8AC0;
};

struct Req {
    char *f0;
    char *f4;
    char *f8;
    char *fC;
    char *f10;
    s32 f14;
    char *f18;
    s32 f1C;
};

extern void func_0011A518(void *, s32, s32);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_01F0C090(char *, s32);
extern char D_0019B8F0[];
extern char D_0019BA90[];
extern char D_0019BAA0[];
extern char D_0019BAA8[];

/* Asserts on missing fields, resets the object's buffers and counters, formats its strings into a local buffer, passes it to the f8ABC handler when no pending flag is set, then sends the request through the object's vtable. */
void func_01EEAF24(Obj *o)
{
    char buf[0x110];
    Req req;

    if (o->f20 == NULL || o->f1C == 0 || o->f24 == NULL) {
        func_01F0C090(D_0019B8F0, 0x30C);
    }
    o->f18 = 0;
    o->f20->vt->f34(o->f20, 0);
    func_0011A518(o->f698, 0, 0x8000);
    o->f28 = 0;
    o->f2C = 0;
    o->f869C = 0;
    o->f30 = 0;
    o->f86A0 = 0;
    func_0011D920((s8 *)buf, (s8 *)D_0019BA90, o->f8, o->f658, o->f24, o->f34);
    req.f0 = o->f8;
    req.f4 = o->f658;
    req.f8 = o->f24;
    req.fC = o->f34;
    req.f14 = 0;
    req.f1C = 0;
    if (o->f8AB4 != 0) {
        req.f10 = o->f86AC;
        req.f18 = D_0019BAA0;
        o->vt->fC(o, &req, o->f8ABC, o->f8AC0);
        o->f8AB4 = 0;
    } else {
        req.f10 = NULL;
        req.f18 = D_0019BAA8;
        if (o->f8ABC == NULL) {
            func_01F0C090(D_0019B8F0, 0x341);
        } else {
            o->f8ABC->vt->f10(o->f8ABC, o->f8AC0, buf);
        }
        o->vt->fC(o, &req, o->f8ABC, o->f8AC0);
    }
}
