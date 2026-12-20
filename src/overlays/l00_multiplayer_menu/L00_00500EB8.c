/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004C50B8 (src/levels/39_multiplayer_menu/L39_004C4F48.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern s32 func_L00_00500EB8(void *, void *);

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

typedef struct S_004C4F48B { s32 pad[0x28]; void *fA0; } S_004C4F48B;

typedef struct S_004C4F48 {
    s32 pad0[0x21];
    void *f84;
    s32 pad1[0x15];
    S_004C4F48B *fDC;
} S_004C4F48;

/* OpenSSL ssl_set_cert(CERT *c, X509 *x) */
typedef struct {
    s32 type;
    char _p4[0x8];
    void *rsa;
} PKEY_004C50B8;
typedef struct {
    void *x509;
    PKEY_004C50B8 *privatekey;
} CPK_004C50B8;
typedef struct {
    char _p0[0x4];
    CPK_004C50B8 *key;
    s32 valid;
    char _pC[0x40 - 0xC];
    CPK_004C50B8 pkeys[5];
} CERT_004C50B8;

extern void *func_L00_004F7BE0(void *);
extern s32 func_L00_00527598(void *, void *);
extern void func_L00_00507DC8(void *, void *);
extern void func_L00_00519EC8(void);
extern s32 func_L00_005269F0(void *);
extern s32 func_004F81D8(void *, void *);
extern void func_L00_004F8220(void *);
extern void func_L00_004F79A0(void *);
extern void func_004F7AC0(void *);

s32 func_L00_00500EB8(void *arg0, void *x) {
    CERT_004C50B8 *c = arg0;
    void *pkey;
    s32 i, ok = 0, bad = 0;

    pkey = func_L00_004F7BE0(x);
    if (pkey == 0) {
        func_L00_004F84C8(0x14, 0xBF, 0x10C, 0, 0);
        return 0;
    }
    i = func_L00_00527598(x, pkey);
    if (i < 0) {
        func_L00_004F84C8(0x14, 0xBF, 0xF7, 0, 0);
        return 0;
    }
    if (c->pkeys[i].privatekey != 0) {
        func_L00_00507DC8(pkey, c->pkeys[i].privatekey);
        func_L00_00519EC8();
        if (c->pkeys[i].privatekey->type == 6 &&
            (func_L00_005269F0(c->pkeys[i].privatekey->rsa) & 1)) {
            ok = 1;
        } else if (!func_004F81D8(x, c->pkeys[i].privatekey)) {
            if (i == 3 || i == 4) {
                i = (i == 3) ? 4 : 3;
                if (c->pkeys[i].privatekey == 0) {
                    ok = 1;
                } else {
                    if (!func_004F81D8(x, c->pkeys[i].privatekey))
                        bad = 1;
                    else
                        ok = 1;
                }
            } else {
                bad = 1;
            }
        } else {
            ok = 1;
        }
    } else {
        ok = 1;
    }
    if (bad) {
        func_L00_004F8220(c->pkeys[i].privatekey);
        c->pkeys[i].privatekey = 0;
    }
    if (c->pkeys[i].x509 != 0)
        func_L00_004F79A0(c->pkeys[i].x509);
    func_004F7AC0(x);
    c->pkeys[i].x509 = x;
    c->key = &c->pkeys[i];
    c->valid = 0;
    return 1;
}
