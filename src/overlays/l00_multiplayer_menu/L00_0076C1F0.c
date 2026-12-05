#include "common.h"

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
    char *f64;
} Type1;

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    char f15[0x13];
    s32 f28;
    s32 f2C;
} Type2;

extern Type1 *D_002233A4;
extern u16 D_002217E0[];
extern u8 D_00172160[];

extern char *func_0011A9EC(char *, char *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern void func_0015CCF0(void);
extern s32 func_01ED4998(u8 *obj, s32 arg1, s32 arg2);
extern s32 func_L00_00774650(u8 *arg0, s32 arg1);

/* Submits a menu request and returns its result buffer on success. */
u8 *func_L00_0076C1F0(u8 *arg0, s32 arg1, s32 arg2) {
    Type2 req;
    Type1 *ctx;
    u8 *profile;
    s32 ok;
    char *name;

    ctx = D_002233A4;
    name = ctx->f64;
    req.f0 = D_002217E0[0];
    func_0011A9EC(req.f15, name);
    req.f28 = arg1;
    req.f2C = arg2;
    arg0[0x23C] = 1;
    ctx->f0 = 1;
    ctx->f8 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED4998((u8 *)&req, (s32)func_0015CCF0, 0));
    profile = D_00172160;
    ok = 1;
    while (arg0[0x23C] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(profile + 0x2C4) != 0) {
            ctx->f10 = 0x27;
            if (ctx->f14 == 0) {
                ctx->f14 = 0x27;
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
    arg0[0x23C] = 0;
    if (ok != 0 && *(s32 *)(arg0 + 0x258) != 0) {
        ctx->f10 = 0x27;
        if (ctx->f14 == 0) {
            ctx->f14 = 0x27;
        }
        ok = 0;
    }
    return ok ? arg0 + 0x240 : NULL;
}
