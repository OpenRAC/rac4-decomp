/* Not matching yet: BYTES 1/572 (tools/try_func.py func_01EF6F04 --diff). Not part of the build. */
/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Sess Sess;
typedef struct SessVt {
    char _p0[0xC];
    s32 (*fC)(Sess *, s32, u16);
} SessVt;
struct Sess {
    char _p0[0xD8];
    SessVt *vt;
};

typedef struct Obj Obj;
typedef struct ObjVt {
    char _p0[0xC];
    void (*fC)(Obj *, s32, char *);
} ObjVt;
struct Obj {
    ObjVt *vt;
};

typedef struct Link {
    s32 f0;
    Sess *f4;
} Link;

typedef struct Req {
    s32 f0;
    char _p4[0x7C];
    Link *f80;
    char _p84[0x30];
    s32 fB4;
    s8 *fB8;
    s32 fBC;
} Req;

typedef struct Mgr {
    char _p0[0x24];
    s32 f24;
} Mgr;

typedef struct Dst {
    char _p0[0x5B10];
    s32 f5B10;
} Dst;

extern s32 func_0011AB04(s8 *);
extern void func_01EE68FC(void *, s8 *, s32);
extern Mgr *func_01EEE12C(void);
extern Obj *func_01EEE39C(void);
extern void func_01EEF814(Mgr *, s32, Req *);
extern void func_01F0C090(char *, s32);
extern char D_0019CCD8[];
extern char D_0019CCF0[];

s32 func_01EF6F04(Req *arg0, Dst *arg1) {
    Sess *sess = arg0->f80->f4;
    Mgr *mgr = func_01EEE12C();
    Obj *obj;

    if (arg0->f0 == 0) {
        func_01F0C090(D_0019CCD8, 0x7B);
    }
    if (sess == 0) {
        func_01F0C090(D_0019CCD8, 0x7C);
    }
    if (arg1 == 0) {
        func_01F0C090(D_0019CCD8, 0x7D);
    }
    if (arg0->fB4 == -1) {
        func_01F0C090(D_0019CCD8, 0x82);
    }
    if (arg0->fB8 == 0) {
        func_01F0C090(D_0019CCD8, 0x88);
    }
    if (mgr->f24 == 0 && sess->vt->fC(sess, 0x11, arg0->fB4) != 0) {
        switch (arg0->fB4) {
        case 0x10:
            func_01EEF814(mgr, 1, arg0);
            break;
        case 0x40:
            func_01EEF814(mgr, 0, arg0);
            break;
        case 0x80:
            func_01EEF814(mgr, 2, arg0);
            break;
        case 0x20:
            func_01EEF814(mgr, 3, arg0);
            break;
        case 4:
            func_01EEF814(mgr, 6, arg0);
            break;
        case 1:
            func_01EEF814(mgr, 7, arg0);
            break;
        case 8:
            func_01EEF814(mgr, 4, arg0);
            break;
        case 2:
            func_01EEF814(mgr, 5, arg0);
            break;
        case 0x100:
        case 0x200:
            break;
        }
        if (arg1->f5B10 == 0) {
            if (func_0011AB04(arg0->fB8)) {
                func_01EE68FC(arg1, arg0->fB8, arg0->fBC);
                obj = func_01EEE39C();
                obj->vt->fC(obj, 1, D_0019CCF0);
            }
            return 0;
        }
    }
    return 1;
}
