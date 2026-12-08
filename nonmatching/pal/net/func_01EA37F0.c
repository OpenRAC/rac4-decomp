/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 48/372 (27 words differ).
 *
 * Stopped after six stock variants. Best p5.c scores 48/372 (27 words). Sharing the
 * invalid-state block at its retail position and using a typed output and two-argument handler
 * improved the original 218-byte difference. Saved s1/s2 assignments remain swapped, the
 * branch to the D_1AFD28 preparation is branch-likely, and the request/callback setup at
 * +0xF4..+0x128 orders the loads and stores differently. The four-argument variant p6
 * increases the difference. Known D_00167F40 slot 0x24 provider func_01EBE028 reads only the
 * context and request pointer, stores the request's callback and user context and dispatches
 * through func_01EC2228. The address transformation func_01EA8C68 forwards its registers
 * despite the existing (void) definition, so its typed contract needs integration attention
 * before landing. The report callback and D_1AFD40/D_1AFD78 declarations should share the ABI
 * established by func_01EA5278.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EA37F0__pal nonmatching/pal/net/func_01EA37F0.c --diff
 */
#include "common.h"

typedef struct { u8 b[8]; } A8;
typedef struct { s32 kind; A8 addr; char _pC[8]; u16 f14; u16 f16; } Src_18;
typedef struct { char _p0[0x14]; s32 f14; } Ctx;
typedef struct { s32 f0; s32 f4; } State;
typedef struct { A8 hdr; s32 f8; void (*fC)(); s32 f10; } Req;
typedef struct { char _p0[0x24]; s32 (*f24)(s32, Req *); } Iface;

extern s32 func_01EA3778(s32);
extern s32 func_01EA8C68(A8 *, A8 *);
extern void func_01EA5278();
extern Ctx *D_00167EFC;
extern Iface *D_00167F40;
extern s32 D_00167F70[];
extern s32 D_1AFD40[];
extern Src_18 D_1AFD28;
extern s32 D_1AFD78[];

s32 func_01EA37F0__pal(s32 a0, State *out) {
    s32 f;
    Req req;
    s32 v;

    if (out == 0) {
        return 0x17;
    }
    out->f4 = 0x1E;
    out->f0 = 1;
    if (a0 == 0) {
        goto invalid;
    }
    if (((s32 *)a0)[0] == 0) {
        out->f4 = 0x26;
        return 0x26;
    }
    f = ((s32 *)a0)[1];
    if (f == 0) {
        goto invalid;
    }
    if (D_00167F70[0] != 0) {
        if (D_1AFD40[0] != 0 && D_1AFD40[1] == 0) {
            ((void (*)(s32 *))f)(D_1AFD40);
            out->f4 = 0;
            return 0;
        }
    }
    if (((s32 *)a0)[2] == 3) {
        func_01EA3778(a0 + 8);
    }
    if (D_1AFD28.kind == 3) {
        goto setup;
    }
invalid:
    out->f4 = 0x17;
    return 0x17;
setup:
    D_1AFD78[0] = ((s32 *)a0)[1];
    func_01EA8C68(&req.hdr, &D_1AFD28.addr);
    req.f8 = D_1AFD28.f14;
    req.fC = func_01EA5278;
    req.f10 = 0;
    v = D_00167F40->f24(D_00167EFC->f14, &req);
    if (v != 0 && (u32)v != 0xD2FE) {
        out->f4 = 0x25;
        return 0x25;
    }
    out->f4 = 0;
    return 0;
}
