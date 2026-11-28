/* Not matching yet: BYTES 218/372 (tools/try_func.py func_01EA37F0 --diff). Not part of the build. */
#include "common.h"

typedef struct { u8 b[8]; } A8;
typedef struct { s32 kind; A8 addr; char _pC[8]; u16 f14; u16 f16; } Src_18;
typedef struct { char _p0[0x14]; s32 f14; } Ctx;
typedef struct { char _p0[0x24]; s32 (*f24)(); } Iface;
typedef struct { A8 hdr; s32 f8; s32 fC; s32 f10; } Req;

extern s32 func_01EA3778(s32);
extern void func_01EA8C68(A8 *, A8 *);
extern void func_01EA5278();
extern Ctx *D_00167EFC;
extern Iface *D_00167F40;
extern s32 D_00167F70[];
extern s32 D_1AFD40[];
extern Src_18 D_1AFD28;
extern s32 D_1AFD78[];

s32 func_01EA37F0(s32 a0, s32 a1) {
    s32 r = 0x17;
    s32 z0 = (a0 == 0);
    s32 f;
    Req req;
    s32 v;

    if (a1 == 0) {
        return r;
    }
    ((s32 *)a1)[1] = 0x1E;
    ((s32 *)a1)[0] = 1;
    if (z0) {
        ((s32 *)a1)[1] = 0x17;
        return r;
    }
    if (((s32 *)a0)[0] == 0) {
        ((s32 *)a1)[1] = 0x26;
        return 0x26;
    }
    f = ((s32 *)a0)[1];
    if (f == 0) {
        ((s32 *)a1)[1] = 0x17;
        return r;
    }
    if (D_00167F70[0] != 0) {
        if (D_1AFD40[0] != 0 && D_1AFD40[1] == 0) {
            ((void (*)(s32 *, s32))f)(D_1AFD40, f);
            ((s32 *)a1)[1] = 0;
            r = 0;
            return r;
        }
    }
    if (((s32 *)a0)[2] == 3) {
        func_01EA3778(a0 + 8);
    }
    if (D_1AFD28.kind != 3) {
        ((s32 *)a1)[1] = 0x17;
        return r;
    }
    D_1AFD78[0] = ((s32 *)a0)[1];
    func_01EA8C68(&req.hdr, &D_1AFD28.addr);
    req.f8 = D_1AFD28.f14;
    req.fC = (s32)func_01EA5278;
    req.f10 = 0;
    v = D_00167F40->f24(D_00167EFC->f14, &req, D_1AFD28.f14, D_00167F40);
    if (v == 0 || (u32)v == 0xD2FE) {
        ((s32 *)a1)[1] = 0;
        r = 0;
        return r;
    }
    ((s32 *)a1)[1] = 0x25;
    return 0x25;
}
