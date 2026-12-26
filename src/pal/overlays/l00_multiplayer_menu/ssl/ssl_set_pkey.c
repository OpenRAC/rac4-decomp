/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004EC870. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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
extern s32 ssl_cert_type_ntsc(void *, void *);
extern s32 ssl_copy_key_parameters(void *, void *);
extern void err_clear_error(void);
extern s32 func_L00_005269F0(void *);
extern s32 ssl_dispatch_key_check(void *, void *);
extern void ssl_dispatch_cert_free_ntsc(void *);
extern void ssl_dispatch_key_free_ntsc(void *);
extern s32 crypto_add_lock(s32 *, s32, s32, const char *, s32);
extern void ERR_put_error(s32, s32, s32, const char *, s32);
extern char str_ssl_rsa_c[];

s32 ssl_set_pkey(CERT *c, PKEY *pkey)
{
    s32 i, ok = 0, bad = 0;

    i = ssl_cert_type_ntsc(0, pkey);
    if (i < 0) {
        ERR_put_error(0x14, 0xC2, 0xF7, 0, 0);
        return 0;
    }

    if (c->pkeys[i].certificate != 0) {
        PKEY *pktmp;
        pktmp = ssl_dispatch_public_key(c->pkeys[i].certificate);
        ssl_copy_key_parameters(pktmp, pkey);
        err_clear_error();

        if ((pkey->type == 6) && (func_L00_005269F0(pkey->rsa) & 1))
            ok = 1;
        else if (!ssl_dispatch_key_check(c->pkeys[i].certificate, pkey)) {
            if ((i == 3) || (i == 4)) {
                i = (i == 3) ? 4 : 3;
                if (c->pkeys[i].certificate == 0) {
                    pktmp = 0;
                    ok = 1;
                } else {
                    if (!ssl_dispatch_key_check(c->pkeys[i].certificate, pkey))
                        bad = 1;
                    else
                        ok = 1;
                }
            } else
                bad = 1;
        } else {
            pktmp = 0;
            ok = 1;
        }
    } else
        ok = 1;

    if (bad) {
        ssl_dispatch_cert_free_ntsc(c->pkeys[i].certificate);
        c->pkeys[i].certificate = 0;
        return 0;
    }

    if (c->pkeys[i].privatekey != 0)
        ssl_dispatch_key_free_ntsc(c->pkeys[i].privatekey);
    crypto_add_lock(&pkey->references, 1, 10, str_ssl_rsa_c, 0x11A);
    c->pkeys[i].privatekey = pkey;
    c->key = &(c->pkeys[i]);

    c->valid = 0;
    return 1;
}
