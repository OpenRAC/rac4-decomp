/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[0x460]; s32 f460; char _p464[0x10]; s32 f474; } Sess;
typedef struct {
    char _p0[0x10];
    s32 (*f10)(s32, s32, void *, void *);
    s32 (*f14)(s32, void *);
    s32 (*f18)(s32, void *);
    s32 (*f1C)(s32, void *);
} Api;
typedef struct { char _p0[0x78]; u8 f78; } Type2;
typedef struct { Sess *obj; s8 f4; char _p5[3]; s32 f8; s32 fC; s32 _p10[9]; s32 f34; s32 f38; s32 f3C; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
typedef struct {
    u8 flag[8];
    u16 buf[12];
    s32 f20;
    u8 _pad[0xC];
    Req_40 q;
    Res_30 res;
} Frame;

extern Api *D_00167F3C;
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01EA1270(Req_40 *, Res_30 *, s32);
extern s32 func_01EA42D8(s32);
extern Type2 *func_01ED2458(Sess *);

s32 func_01ED2A78(Sess *s, s32 a1, s32 a2) {
    Frame fr;
    Type2 *t;
    s32 r;
    s32 v;

    if (s == NULL) {
        return 0x17;
    }
    t = func_01ED2458(s);
    if (t == NULL) {
        return 0x1E;
    }
    r = func_01EA42D8(D_00167F3C->f1C(s->f474, fr.flag));
    if (r != 0) {
        return r;
    }
    fr.f20 = t->f78;
    r = func_01EA42D8(D_00167F3C->f10(s->f474, 0, &fr.buf[0], &fr.buf[8]));
    if (r != 0) {
        return r;
    }
    r = func_01EA42D8(D_00167F3C->f10(s->f474, 1, &fr.buf[4], &fr.buf[10]));
    if (r != 0) {
        return r;
    }
    v = (a2 != 0) ? 0x1B : 0x18;
    func_0011A518(&fr.q, 0, 0x40);
    fr.q.f4 = 0x50;
    fr.q.fC = a1;
    fr.q.f34 = s->f460;
    fr.q.f8 = v;
    fr.q.f38 = 0x24;
    fr.q.obj = s;
    fr.q.f3C = (s32)fr.flag;
    return func_01EA1270(&fr.q, &fr.res, 0);
}
