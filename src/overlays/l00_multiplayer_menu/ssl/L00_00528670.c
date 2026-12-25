/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 type;
    s32 save_type;
    s32 references;
    void *rsa;
} PKEY;

typedef struct {
    void *x509;
    PKEY *privatekey;
} CPK;

typedef struct {
    s32 pad0;
    CPK *key;
    s32 valid;
    u8 padC[0x40 - 0xC];
    CPK pkeys[5];
} CERT;

extern void *ssl_dispatch_public_key(void *);
extern s32 func_L00_00527598(void *, void *);
extern s32 ssl_copy_key_parameters(void *, void *);
extern void err_clear_error(void);
extern s32 func_L00_005269F0(void *);
extern s32 ssl_dispatch_key_check(void *, void *);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_key_free(void *);
extern s32 func_L00_004FAAF0(s32 *, s32, s32, const char *, s32);
extern void ERR_put_error(s32, s32, s32, const char *, s32);
extern char D_L00_004AE7E0[];

/* Stores a private key in the certificate slot of its type, checking it against the certificate. */
s32 func_L00_00528670(CERT *c, PKEY *pkey)
{
    s32 i, bad = 0;

    i = func_L00_00527598(0, pkey);
    if (i < 0) {
        ERR_put_error(0x14, 0xC2, 0xF7, 0, 0);
        return 0;
    }

    if (c->pkeys[i].x509 != 0) {
        PKEY *pktmp;
        pktmp = ssl_dispatch_public_key(c->pkeys[i].x509);
        ssl_copy_key_parameters(pktmp, pkey);
        err_clear_error();

        if ((pkey->type == 6) && (func_L00_005269F0(pkey->rsa) & 1)) {
            /* a key held by a device: it cannot be compared */
        } else if (!ssl_dispatch_key_check(c->pkeys[i].x509, pkey)) {
            if ((i == 3) || (i == 4)) {
                i = (i == 3) ? 4 : 3;
                if (c->pkeys[i].x509 == 0) {
                    pktmp = 0; /* FAKEMATCH: a dead store; it makes flow and the register allocator see a second life of pktmp and leaves no code. */
                } else if (!ssl_dispatch_key_check(c->pkeys[i].x509, pkey)) {
                    bad = 1;
                }
            } else
                bad = 1;
        } else {
            pktmp = 0; /* FAKEMATCH: a dead store; it makes flow and the register allocator see a second life of pktmp and leaves no code. */
        }
    }

    if (bad) {
        ssl_dispatch_cert_free(c->pkeys[i].x509);
        c->pkeys[i].x509 = 0;
        return 0;
    }

    if (c->pkeys[i].privatekey != 0)
        ssl_dispatch_key_free(c->pkeys[i].privatekey);
    func_L00_004FAAF0(&pkey->references, 1, 10, D_L00_004AE7E0, 0x11A);
    c->pkeys[i].privatekey = pkey;
    c->key = &(c->pkeys[i]);

    c->valid = 0;
    return 1;
}
