/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
typedef struct Table Table;
typedef struct Obj Obj;
struct Table {
    s32 f0, f4, f8;
    s32 (*fC)(Obj *, s32, s32);
};
struct Obj {
    char _p0[0xD8];
    Table *fD8;
};
typedef struct {
    Table *vt;
} Sink;
typedef struct {
    s32 f0;
    Obj *f4;
} Type2;
struct Type1 {
    s32 f0;
    char _p4[0x7C];
    Type2 *f80;
    char _p84[0x30];
    s32 fB4;
    s32 fB8;
    s32 fBC;
};
typedef struct {
    char _p0[0x24];
    s32 f24;
} Link;
typedef struct {
    char _p0[0x5B10];
    s32 f5B10;
} Ctx;

extern Link *func_01EEE12C(Type1 *);
extern void func_01EEF814(Link *, s32, Type1 *);
extern s32 libc_strlen(s32) __attribute__((pure));
extern void func_01EE68FC(Ctx *, s32, s32);
extern Sink *func_01EEE39C(void);
extern void assert_fail(void *, s32);
extern s32 D_0019CCD8[];
extern s32 D_0019CCF0[];

/* The length of a request's text. */
static inline s32 text_length(s32 text) {
    return libc_strlen(text);
}

/* Runs the request of the object's kind; returns 0 once it has been handed on. */
s32 func_01EF6F04(Type1 *arg0, Ctx *arg1) {
    Obj *obj;
    Link *link;
    Sink *sink;

    obj = arg0->f80->f4;
    link = func_01EEE12C(arg0);
    if (arg0->f0 == 0) {
        assert_fail(D_0019CCD8, 0x7B);
    }
    if (obj == 0) {
        assert_fail(D_0019CCD8, 0x7C);
    }
    if (arg1 == 0) {
        assert_fail(D_0019CCD8, 0x7D);
    }
    if (arg0->fB4 == -1) {
        assert_fail(D_0019CCD8, 0x82);
    }
    if (arg0->fB8 == 0) {
        assert_fail(D_0019CCD8, 0x88);
    }
    if (link->f24 == 0) {
        if (obj->fD8->fC(obj, 0x11, (u16)arg0->fB4) != 0) {
            switch (arg0->fB4) {
            case 0x100: case 0x200:
                break;
            case 0x10:
                func_01EEF814(link, 1, arg0);
                break;
            case 0x40:
                func_01EEF814(link, 0, arg0);
                break;
            case 0x80:
                func_01EEF814(link, 2, arg0);
                break;
            case 0x20:
                func_01EEF814(link, 3, arg0);
                break;
            case 4:
                func_01EEF814(link, 6, arg0);
                break;
            case 1:
                func_01EEF814(link, 7, arg0);
                break;
            case 8:
                func_01EEF814(link, 4, arg0);
                break;
            case 2:
                func_01EEF814(link, 5, arg0);
                break;
            }
            if (arg1->f5B10 == 0) {
                if (text_length(arg0->fB8) != 0) {
                    func_01EE68FC(arg1, arg0->fB8, arg0->fBC);
                    sink = func_01EEE39C();
                    sink->vt->fC((Obj *)sink, 1, (s32)D_0019CCF0);
                }
                return 0;
            }
        }
    }
    return 1;
}
