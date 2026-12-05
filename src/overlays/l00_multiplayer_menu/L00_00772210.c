#include "common.h"

typedef struct {
    u16 f0;
    u8 pad2[0x16];
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0xC];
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
} Type2;

extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern void func_0015D728(void);
extern s32 func_01ED80F8(void *, void (*)(void), s32);
extern s32 func_L00_00774650(u8 *arg0, s32 arg1);
extern u16 D_00221838[];
extern Type2 *D_002233A4;
extern u8 D_172160[];

/* Starts a menu request with three arguments and returns a pointer to its result on success. */
u8 *func_L00_00772210(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Type1 sp;
    Type2 *ctx;
    u8 *state;
    s32 ok;

    sp.f0 = D_00221838[0];
    sp.f18 = arg1;
    sp.f1C = arg2;
    sp.f20 = arg3;
    ctx = D_002233A4;
    arg0[0x14] = 1;
    ctx->f0 = 1;
    ctx->f8 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED80F8(&sp, func_0015D728, 0));
    state = D_172160;
    ok = 1;
    while (arg0[0x14] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(state + 0x2C4) != 0) {
            ctx->f10 = 0x66;
            if (ctx->f14 == 0) {
                ctx->f14 = 0x66;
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
    arg0[0x14] = 0;
    ctx->f0 = 0;
    if (ok != 0 && *(s32 *)(arg0 + 0x50) != 0) {
        ok = 0;
    }
    return ok ? arg0 + 0x38 : NULL;
}
