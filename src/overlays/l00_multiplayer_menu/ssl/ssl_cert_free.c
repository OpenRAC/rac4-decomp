/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004C3498 (src/levels/39_multiplayer_menu/L39_004C3428.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* OpenSSL ssl_cert_free (ssl_cert.c) */
typedef struct {
    void *x509;
    void *privatekey;
} K_004C3498;
typedef struct {
    char _p0[0x20];
    void *first_rsa_key;
    void *second_rsa_key;
    void *third_rsa_key;
    void *first_dh_key;
    void *second_dh_key;
    char _p34[0x40 - 0x34];
    K_004C3498 pkeys[5];
    void *extra_certs;
    s32 references;
} S_004C3498;

extern char str_ssl_cert_c[];
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void rsa_free(void *);
extern void dh_free(void *);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_key_free(void *);
extern void sk_pop_free(void *, void (*)(void *));
extern void crypto_free(void *);

/* Drops a reference to the certificate container; when none is left, frees its temporary keys,
   its five certificate and key pairs, its extra chain and the container. */
void ssl_cert_free(void *cert) {
    S_004C3498 *c = cert;
    s32 i;

    i = crypto_add_lock(&c->references, -1, 0xD, str_ssl_cert_c, 0x4F);
    if (i > 0) {
        return;
    }
    if (c->first_rsa_key != 0) {
        rsa_free(c->first_rsa_key);
    }
    if (c->second_rsa_key != 0) {
        rsa_free(c->second_rsa_key);
    }
    if (c->third_rsa_key != 0) {
        rsa_free(c->third_rsa_key);
    }
    if (c->first_dh_key != 0) {
        dh_free(c->first_dh_key);
    }
    if (c->second_dh_key != 0) {
        dh_free(c->second_dh_key);
    }
    for (i = 0; i < 5; i++) {
        if (c->pkeys[i].x509 != 0) {
            ssl_dispatch_cert_free(c->pkeys[i].x509);
        }
        if (c->pkeys[i].privatekey != 0) {
            ssl_dispatch_key_free(c->pkeys[i].privatekey);
        }
    }
    if (c->extra_certs != 0) {
        sk_pop_free(c->extra_certs, ssl_dispatch_cert_free);
    }
    crypto_free(c);
}
