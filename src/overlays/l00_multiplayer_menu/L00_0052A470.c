/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void func_L00_00538258(void *);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN;
typedef struct {
    u8 pad[0x110];
} CTX;
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} AI;
typedef struct {
    u8 pad0[0x10];
    BN *q;
    u8 pad14[0x1C - 0x14];
    BN *priv_key;
    BN *kinv;
    BN *r;
} DSA;
extern s32 func_L00_00538220(void *);
extern void func_L00_00538180(BN *);
extern s32 func_L00_00537F68(BN *);
extern s32 func_L00_005196B0(DSA *, CTX *, BN **, BN **);
extern BN *func_L00_00538590(u8 *, s32, BN *);
extern s32 func_L00_0053B900(BN *, BN *, BN *, BN *, CTX *);
extern s32 func_L00_005377B0(BN *, BN *, BN *);
extern s32 func_L00_005387E0(void *, void *);
extern s32 func_L00_00537BB0(BN *, BN *, BN *);
extern s32 func_L00_005386D0(BN *, u8 *);
extern s32 func_L00_00535150(AI *, u8 **);
extern void func_L00_00535E08(void *, s32, s32, s32, s32);
extern void func_L00_00537FB0(void *);

/* DSA_sign: Sign dlen bytes at dgst using dsa and encode both signature integers in sig. Set
 * siglen and return 1 on success or zero on failure. Type is unused. */
s32 func_L00_0052A470(s32 type, u8 *dgst, s32 dlen, u8 *sig, u32 *siglen, DSA *dsa) {
    CTX ctx;
    BN message;
    BN product;
    BN s;
    u8 rbuf[64];
    u8 sbuf[64];
    AI r_integer;
    AI s_integer;
    BN *kinv;
    BN *r;
    u8 *cursor;
    s32 size, ok = 0, reason = 0x803;
    long length;

    r = 0;
    kinv = 0;
    func_L00_00538220(&ctx);
    func_L00_00538180(&message);
    func_L00_00538180(&product);
    func_L00_00538180(&s);

    size = (func_L00_00537F68(dsa->q) + 7) / 8;
    if (dlen > size || dlen > 52) {
        reason = 100;
        goto err;
    }

    if (dsa->kinv == 0 || dsa->r == 0) {
        if (!func_L00_005196B0(dsa, &ctx, &kinv, &r)) {
            goto err;
        }
    } else {
        kinv = dsa->kinv;
        dsa->kinv = 0;
        r = dsa->r;
        dsa->r = 0;
    }

    if (func_L00_00538590(dgst, dlen, &message) == 0) goto err;
    if (!func_L00_0053B900(&product, dsa->priv_key, r, dsa->q, &ctx)) goto err;
    if (!func_L00_005377B0(&s, &product, &message)) goto err;
    if (func_L00_005387E0(&s, dsa->q) > 0) {
        func_L00_00537BB0(&s, &s, dsa->q);
    }
    if (!func_L00_0053B900(&s, &s, kinv, dsa->q, &ctx)) goto err;

    r_integer.data = rbuf;
    r_integer.type = 2;
    r_integer.length = func_L00_005386D0(r, r_integer.data);
    s_integer.data = sbuf;
    s_integer.type = 2;
    s_integer.length = func_L00_005386D0(&s, s_integer.data);

    length = func_L00_00535150(&r_integer, 0);
    length += func_L00_00535150(&s_integer, 0);

    cursor = sig;
    func_L00_00535E08(&cursor, 1, length, 16, 0);
    func_L00_00535150(&r_integer, &cursor);
    func_L00_00535150(&s_integer, &cursor);
    *siglen = cursor - sig;
    ok = 1;
    goto done;
err:
    func_L00_004F84C8(10, 0x69, reason, 0, 0);
done:
    func_L00_00538258(&ctx);
    if (kinv != 0) func_L00_00537FB0(kinv);
    if (r != 0) func_L00_00537FB0(r);
    func_L00_00537FB0(&message);
    func_L00_00537FB0(&product);
    func_L00_00537FB0(&s);
    return ok;
}
