/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 type;
    s32 save_type;
    s32 references;
    void *rsa;
} PKEY;

typedef struct {
    void *certificate;
    PKEY *privatekey;
} CertPkey;

typedef struct {
    s32 pad0;
    CertPkey *key;
    s32 valid;
    u8 padC[0x40 - 0xC];
    CertPkey pkeys[5];
} CERT;

extern void *ssl_dispatch_public_key(void *);
extern s32 ssl_cert_type(void *, void *);
extern s32 ssl_copy_key_parameters(void *, void *);
extern void err_clear_error(void);
extern s32 func_L00_005269F0(void *);
extern s32 ssl_dispatch_key_check(void *, void *);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_key_free(void *);
extern s32 crypto_add_lock(s32 *, s32, s32, const char *, s32);
extern void ERR_put_error(s32, s32, s32, const char *, s32);
extern char str_ssl_rsa_c[];

/* Stores a private key in the certificate slot of its type, checking it against the certificate. */
s32 ssl_set_pkey(CERT *c, PKEY *pkey)
{
    s32 i, bad = 0;

    i = ssl_cert_type(0, pkey);
    if (i < 0) {
        ERR_put_error(0x14, 0xC2, 0xF7, 0, 0);
        return 0;
    }

    if (c->pkeys[i].certificate != 0) {
        PKEY *pktmp;
        pktmp = ssl_dispatch_public_key(c->pkeys[i].certificate);
        ssl_copy_key_parameters(pktmp, pkey);
        err_clear_error();

        if ((pkey->type == 6) && (func_L00_005269F0(pkey->rsa) & 1)) {
            /* a key held by a device: it cannot be compared */
        } else if (!ssl_dispatch_key_check(c->pkeys[i].certificate, pkey)) {
            if ((i == 3) || (i == 4)) {
                i = (i == 3) ? 4 : 3;
                if (c->pkeys[i].certificate == 0) {
                    pktmp = 0; /* FAKEMATCH: a dead store; it makes flow and the register allocator see a second life of pktmp and leaves no code. */
                } else if (!ssl_dispatch_key_check(c->pkeys[i].certificate, pkey)) {
                    bad = 1;
                }
            } else
                bad = 1;
        } else {
            pktmp = 0; /* FAKEMATCH: a dead store; it makes flow and the register allocator see a second life of pktmp and leaves no code. */
        }
    }

    if (bad) {
        ssl_dispatch_cert_free(c->pkeys[i].certificate);
        c->pkeys[i].certificate = 0;
        return 0;
    }

    if (c->pkeys[i].privatekey != 0)
        ssl_dispatch_key_free(c->pkeys[i].privatekey);
    crypto_add_lock(&pkey->references, 1, 10, str_ssl_rsa_c, 0x11A);
    c->pkeys[i].privatekey = pkey;
    c->key = &(c->pkeys[i]);

    c->valid = 0;
    return 1;
}
