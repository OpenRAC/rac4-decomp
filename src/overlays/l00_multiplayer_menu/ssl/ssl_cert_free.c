/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004C3498 (src/levels/39_multiplayer_menu/L39_004C3428.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/levels.h"

/* OpenSSL ssl_cert_free (ssl_cert.c) */
typedef struct {
    void *x509;
    void *privatekey;
} K_004C3498;
typedef struct {
    char _p0[0x20];
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    void *f30;
    char _p34[0x40 - 0x34];
    K_004C3498 pkeys[5];
    void *extra_certs;
    s32 references;
} S_004C3498;

extern char D_004AC9C0[];
extern s32 func_L00_004FAAF0(void *, s32, s32, char *, s32);
extern void rsa_free(void *);
extern void dh_free(void *);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_key_free(void *);
extern void func_L00_00508310(void *, void (*)(void *));
extern void crypto_free(void *);

/* Drops a reference to the certificate container; when none is left, frees its temporary keys,
   its five certificate and key pairs, its extra chain and the container. */
void ssl_cert_free(void *cert) {
    S_004C3498 *c = cert;
    s32 i;

    i = func_L00_004FAAF0(&c->references, -1, 0xD, D_004AC9C0, 0x4F);
    if (i > 0) {
        return;
    }
    if (c->f20 != 0) {
        rsa_free(c->f20);
    }
    if (c->f24 != 0) {
        rsa_free(c->f24);
    }
    if (c->f28 != 0) {
        rsa_free(c->f28);
    }
    if (c->f2C != 0) {
        dh_free(c->f2C);
    }
    if (c->f30 != 0) {
        dh_free(c->f30);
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
        func_L00_00508310(c->extra_certs, ssl_dispatch_cert_free);
    }
    crypto_free(c);
}
