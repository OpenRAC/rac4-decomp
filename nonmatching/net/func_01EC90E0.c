/* Not matching yet: BYTES 76/344 (tools/try_func.py func_01EC90E0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Type1 Type1;
typedef struct { char _p0[0x460]; s32 f460; } Obj_464;
struct Type1 {
    char _p0[0x48];
    void *(*f48)(void *, s32);
    char _p4c[0x138 - 0x4c];
    Obj_464 *f138;
};

typedef struct { char _p0[0x400]; void *f400; s32 f404; } Arg0;
typedef struct { char _p0[0xC]; s32 fC; } S2;
typedef struct {
    char _p0[4];
    u16 f4; u16 f6; u16 f8; u16 fA; u16 fC;
    u16 fE; u16 f10; u16 f12; u16 f14; u16 f16;
    char f18[0xC];
} Res;
typedef struct {
    s8 f0;
    char _p1[7];
    u16 f8, fA, fC, fE, f10;
    char _p12[4];
    char f16[0xC];
} Payload;

typedef struct { Obj_464 *obj; s8 f4; char _p5[3]; s32 f8; s32 fC; s32 _p10[9]; s32 f34; s32 f38; s32 f3C; } Req_40;
typedef struct { s32 _p[12]; } Res_30;

extern void func_0011A518(void *, s32, s32);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_01EA1270(Req_40 *, Res_30 *, s32);
extern s8 func_01EA4EE0(s32);
extern Type1 *D_00167F38;

s32 func_01EC90E0(Arg0 *arg0, s32 arg1)
{
    Payload p;
    Req_40 q;
    Res_30 res;
    S2 *temp_s2;
    Res *var_s0;
    s32 var_v0;

    var_v0 = 0x17;
    var_s0 = NULL;
    if ((u32)(arg1 + 1) >= 0x101U) {
        return var_v0;
    }
    var_v0 = 8;
    if (arg0 == NULL) {
        return var_v0;
    }
    temp_s2 = arg0->f400;
    if (temp_s2 == NULL) {
        return var_v0;
    }
    if (D_00167F38 != NULL) {
        var_s0 = D_00167F38->f48(arg0, arg0->f404);
    }
    var_v0 = 0x15;
    if (var_s0 == NULL) {
        return var_v0;
    }
    if (D_00167F38 == NULL) {
        return var_v0;
    }
    if ((u32)(temp_s2->fC - 4) >= 2U) {
        return var_v0;
    }
    p.f0 = func_01EA4EE0(arg0->f404);
    p.f8 = var_s0->f4;
    p.fA = var_s0->f8;
    p.fC = var_s0->fC;
    p.fE = var_s0->f10;
    p.f10 = var_s0->f14;
    func_0011AFC8(p.f16, var_s0->f18, 0xC);
    func_0011A518(&q, 0, 0x40);
    q.f4 = 0x50;
    q.fC = arg1;
    q.f8 = 0xF;
    q.obj = D_00167F38->f138;
    q.f34 = q.obj->f460;
    q.f3C = (s32)&p;
    q.f38 = 0x24;
    func_01EA1270(&q, &res, 0);
    var_v0 = 0;
    return var_v0;
}
