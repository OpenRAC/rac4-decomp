/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004C50B8 (src/levels/39_multiplayer_menu/L39_004C4F48.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 ssl_set_cert(void *, void *);

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

typedef struct S_004C4F48B { s32 pad[0x28]; void *cert; } S_004C4F48B;

typedef struct S_004C4F48 {
    s32 pad0[0x21];
    void *cert;
    s32 pad1[0x15];
    S_004C4F48B *ctx;
} S_004C4F48;

/* OpenSSL ssl_set_cert(CERT *c, X509 *x509) */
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

extern void *ssl_dispatch_public_key(void *);
extern s32 ssl_cert_type(void *, void *);
extern void ssl_copy_key_parameters(void *, void *);
extern void err_clear_error(void);
extern s32 func_L00_005269F0(void *);
extern s32 func_004F81D8(void *, void *);
extern void ssl_dispatch_key_free(void *);
extern void ssl_dispatch_cert_free(void *);
extern void vif_copy_buffer_256(void *);

/* Puts a certificate in the slot for its key type, dropping a private key that does not match
   it, and makes that slot current. Returns 1, or 0 on an unsupported certificate. */
s32 ssl_set_cert(void *cert, void *x509) {
    CERT_004C50B8 *c = cert;
    void *pkey;
    s32 i, ok = 0, bad = 0;

    pkey = ssl_dispatch_public_key(x509);
    if (pkey == 0) {
        ERR_put_error(0x14, 0xBF, 0x10C, 0, 0);
        return 0;
    }
    i = ssl_cert_type(x509, pkey);
    if (i < 0) {
        ERR_put_error(0x14, 0xBF, 0xF7, 0, 0);
        return 0;
    }
    if (c->pkeys[i].privatekey != 0) {
        ssl_copy_key_parameters(pkey, c->pkeys[i].privatekey);
        err_clear_error();
        if (c->pkeys[i].privatekey->type == 6 &&
            (func_L00_005269F0(c->pkeys[i].privatekey->rsa) & 1)) {
            ok = 1;
        } else if (!func_004F81D8(x509, c->pkeys[i].privatekey)) {
            if (i == 3 || i == 4) {
                i = (i == 3) ? 4 : 3;
                if (c->pkeys[i].privatekey == 0) {
                    ok = 1;
                } else {
                    if (!func_004F81D8(x509, c->pkeys[i].privatekey))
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
        ssl_dispatch_key_free(c->pkeys[i].privatekey);
        c->pkeys[i].privatekey = 0;
    }
    if (c->pkeys[i].x509 != 0)
        ssl_dispatch_cert_free(c->pkeys[i].x509);
    vif_copy_buffer_256(x509);
    c->pkeys[i].x509 = x509;
    c->key = &c->pkeys[i];
    c->valid = 0;
    return 1;
}
