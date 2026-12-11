/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"

typedef struct {
    u8 pad0[0xC];
    s32 fC;
} Sub400;

typedef struct {
    u8 pad0[0x400];
    Sub400 *f400;
    s32 f404;
} Arg0;

typedef struct {
    u8 pad0[0x4];
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    char f18[0xC];
} Info;

typedef struct {
    u8 pad0[0x460];
    s32 f460;
} Sub138;

typedef struct {
    u8 pad0[0x48];
    Info *(*f48)(Arg0 *, s32);
    u8 pad4C[0xEC];
    Sub138 *f138;
} Global167F38;

typedef struct {
    u8 f0;
    u8 pad1[0x7];
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
    u16 f10;
    u8 pad12[0x4];
    char f16[0xC];
    u8 pad22[0x2];
} Pkt24;

typedef struct {
    Sub138 *f0;
    u8 f4;
    u8 pad5[0x3];
    s32 f8;
    s32 fC;
    u8 pad10[0x24];
    s32 f34;
    s32 f38;
    Pkt24 *f3C;
} Req40;

typedef struct {
    u8 pad0[0x30];
} Res30;

extern void *func_0011A518(void *, s32, s32);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_01EA1270(void *q, void *res, s32 c);
extern s32 func_01EA4EE0(s32 arg0);

extern Global167F38 *D_00167F38;

/* Validates inputs and sends a 0x24-byte info packet via func_01EA1270. */
s32 func_01EC90E0(Arg0 *arg0, s32 arg1) {
    Pkt24 pkt;
    Req40 req;
    Res30 res;
    Info *info;
    Sub400 *sub;
    u16 v4, v8, vC, v10, v14;

    info = 0;
    if (arg1 < -1 || arg1 > 0xFF) {
        return 0x17;
    }
    if (arg0 == 0) {
        return 8;
    }
    sub = arg0->f400;
    if (sub == 0) {
        return 8;
    }
    if (D_00167F38 != 0) {
        info = D_00167F38->f48(arg0, arg0->f404);
    }
    if (info != 0 && D_00167F38 != 0 && (sub->fC == 4 || sub->fC == 5)) {
        pkt.f0 = func_01EA4EE0(arg0->f404);
        v8 = info->f8;
        vC = info->fC;
        v10 = info->f10;
        v14 = info->f14;
        v4 = info->f4;
        pkt.fA = v8;
        pkt.fC = vC;
        pkt.fE = v10;
        pkt.f8 = v4;
        pkt.f10 = v14;
        func_0011AFC8(pkt.f16, info->f18, 0xC);
        func_0011A518(&req, 0, 0x40);
        req.f4 = 0x50;
        req.f0 = D_00167F38->f138;
        req.fC = arg1;
        req.f3C = &pkt;
        req.f34 = req.f0->f460;
        req.f8 = 0xF;
        req.f38 = 0x24;
        func_01EA1270(&req, &res, 0);
        return 0;
    }
    return 0x15;
}
