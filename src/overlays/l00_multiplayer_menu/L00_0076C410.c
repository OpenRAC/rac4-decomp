#include "common.h"

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    u8 padC[0x10];
    u8 f1C;
} Type1;

typedef struct {
    u8 f0[4];
} Type2;

typedef struct {
    u16 f0;
    u8 pad2[0x16];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[4];
    union {
        Type2 bytes;
        s32 word;
    } f2C;
    u8 pad30[4];
} Type3;

extern Type1 *D_002233A4;
extern u16 D_002217E0[];
typedef struct {
    u8 pad0[0x2C4];
    s32 f2C4;
} Type4;

extern Type4 D_172160[];
extern s32 D_1722A4[];

extern s32 func_0011AB04(u8 *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern void func_0015CD90(void);
extern s32 func_01ED83D8(u8 *obj, s32 arg1, s32 arg2);
extern s32 func_L00_00774650(u8 *arg0, s32 arg1);

/* Submits a menu request with the supplied or default value and returns its result buffer. */
u8 *func_L00_0076C410(u8 *arg0, s32 arg1, u8 *arg2) {
    Type3 req;
    Type1 *ctx;
    Type4 *profile;
    u8 *result;
    s32 ok;

    ctx = D_002233A4;
    req.f20 = arg1;
    req.f0 = D_002217E0[0];
    req.f1C = 5;
    if (arg2 != NULL && func_0011AB04(arg2) != 0) {
        if (func_0011AB04((u8 *)D_1722A4) != 0) {
            req.f18 = 2;
            req.f24 = D_1722A4[0];
        } else {
            req.f18 = 1;
        }
        req.f2C.bytes = *(Type2 *)arg2;
    } else {
        req.f18 = 3;
        req.f2C.word = D_1722A4[0];
    }
    arg0[0xD0] = 1;
    ctx->f0 = 1;
    ctx->f8 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED83D8((u8 *)&req, (s32)func_0015CD90, 0));
    profile = D_172160;
    ok = 1;
    result = arg0 + 0xD4;
    while (arg0[0xD0] != 0) {
        if (func_0015B558() != 0 || profile->f2C4 != 0) {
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
    arg0[0xD0] = 0;
    /* The record's status word (+0x18) also clears the flag, which this function never returns. */
    if (ok != 0 && *(s32 *)(arg0 + 0xEC) != 0) {
        ok = 0;
    }
    return result;
}
