/* NTSC-U: SIZE ours 388 / disc 396.
 * Request polling and post-reply branching still use a shorter layout.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00771528 nonmatching/l00_multiplayer_menu/func_L00_00771528.c --diff
 */
#include "common.h"

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    u8 pad2C[4];
} Type1;

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    u8 padC[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x47];
    u8 *f64;
} Type2;

typedef struct {
    u8 pad0[0x1C];
    u8 f1C;
    u8 pad1D[3];
    s32 f20;
} Type3;

extern Type2 *D_002233A4;
extern u16 D_00221830[];
extern u8 D_172160[];
extern s32 func_0011A9EC(void *, void *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32);
extern s32 func_0015B558(void);
extern void func_0015D218(void);
extern s32 func_01ED7320(u8 *, s32, s32);
extern s32 func_L00_00774650(u8 *, s32);
extern s32 func_L00_00771888(Type3 *);
extern s32 func_L00_00771028(void *);

/* Submits the request and runs the follow-up steps after a successful reply. */
s32 func_L00_00771528(Type3 *obj, s32 arg1)
{
    Type1 request;
    Type2 *ctx = D_002233A4;
    s32 ok = 1;
    u8 *state;

    request.f0 = D_00221830[0];
    func_0011A9EC(request.f15, ctx->f64);
    request.f28 = arg1;
    obj->f1C = 1;
    ctx->f0 = 1;
    ctx->f8 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED7320((u8 *)&request, (s32)func_0015D218, 0));
    state = D_172160;
    while (obj->f1C != 0) {
        if (func_0015B558() != 0 || *(s32 *)(state + 0x2C4) != 0) {
            ctx->f10 = 0x42;
            if (ctx->f14 == 0) {
                ctx->f14 = 0x42;
            }
            ok = 0;
            break;
        }
        ctx->f1C = 1;
        func_0015A050();
        ctx->f1C = 0;
        if (func_L00_00774650((u8 *)ctx, 1) == 0) {
            ok = 0;
            break;
        }
    }
    ctx->f0 = 0;
    obj->f1C = 0;
    if (ok != 0) {
        if (obj->f20 == -989) {
            ok = 0;
        } else if (obj->f20 == -988) {
            ctx->f10 = 0x42;
            if (ctx->f14 == 0) {
                ctx->f14 = 0x42;
            }
        }
        if (ok != 0) {
            ok = func_L00_00771888(obj);
            if (ok != 0) {
                ok = func_L00_00771028(obj);
            }
        }
    }
    return ok;
}
