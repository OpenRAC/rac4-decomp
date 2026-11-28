/* Not matching yet: BYTES 100/316 (tools/try_func.py func_00155FE0 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    void *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Arg;

typedef struct {
    u8 pad0[0x14];
    void *f14;
    s32 f18;
    void *f1C;
    s32 f20;
    s32 f24;
} Node;

typedef struct {
    u8 p0[4];
    s32 f4;
    s32 f8;
    u8 p2[8];
    void *f14;
} Stack;

extern int func_00126BA0();
extern int func_00126BB0();
extern void func_00126BE0(s32);
extern void func_001294F0(char *fmt, ...);
extern s32 func_00129B18(s32, void *, s32, s32, s32, s32);
extern void *func_00155C20(void *arg0);
extern void func_00155CC8(void *o);

extern u8 D_001A4638[];
extern u8 D_001A4680[];
extern u8 D_1BB840[];

s32 func_00155FE0(Arg *arg0, s32 arg1) {
    Node *t;
    Stack s;
    s32 v;
    s32 s2;
    s32 a;
    u8 *q;

    if (arg1 != 0) {
        func_001294F0((char *)D_001A4638);
        return -1;
    }
    a = arg0->f28;
    func_00126BE0(a);
    t = func_00155C20(D_1BB840);
    if (t == NULL) {
        return -1;
    }
    v = t->f18;
    arg0->f0 = t;
    arg0->f4 = v;
    t->f14 = t;
    t->f1C = arg0;
    t->f20 = arg0->f10;
    t->f24 = arg0->f24;
    q = D_001A4680;
    s.f14 = q;
    s.f8 = 0;
    s.f4 = 1;
    arg0->f8 = func_00126BA0(&s, q);
    s2 = arg0->f8;
    if (s2 < 0) {
        func_00155CC8(t);
        return -3;
    }
    if (func_00129B18(0x8000001D, t, 0x40, 0, 0, 0) == 0) {
        func_00155CC8(t);
        func_00126BB0(s2);
        return -2;
    }
    func_00126BE0(s2);
    func_00126BB0(s2);
    if (arg0->f2C == 1) {
        func_00126BB0(arg0->f28);
    }
    return arg0->f2C;
}
