/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[0x460]; s32 f460; char _p464[0x10]; s32 f474; } Sess;
typedef struct { char _p0[0x14]; s32 (*f14)(s32, u16 *); s32 (*f18)(s32, u16 *); } Api;
typedef struct { Sess *obj; s8 f4; char _p5[3]; s32 f8; s32 fC; s32 _p10[9]; s32 f34; s32 f38; s32 f3C; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
extern Api *D_00167F3C;
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01EA1270(Req_40 *, Res_30 *, s32);
extern s32 func_01ED2488(Sess *, s32);

s32 func_01ED2CA0(Sess *s, s32 unused, s32 b, u8 *arg3) {
    u16 sp70;
    u16 sp72;
    u8 flag;
    Req_40 q;
    Res_30 res;
    s32 r;

    sp70 = 0xFFFE;
    sp72 = 0xFFFE;
    D_00167F3C->f14(s->f474, &sp70);
    D_00167F3C->f18(s->f474, &sp72);

    if (sp70 != 0xFFFE && sp70 == sp72) {
        if (*arg3 != 0) {
            r = func_01ED2488(s, b);
            if (r != 0) {
                return r;
            }
        } else {
            flag = 0;
            func_0011A518(&q, 0, 0x40);
            q.f4 = 0x50;
            q.fC = b;
            q.f34 = s->f460;
            q.f8 = 0x24;
            q.f38 = 1;
            q.f3C = (s32)&flag;
            q.obj = s;
            r = func_01EA1270(&q, &res, 0);
            if (r != 0) {
                return r;
            }
        }
    }
    return 1;
}
