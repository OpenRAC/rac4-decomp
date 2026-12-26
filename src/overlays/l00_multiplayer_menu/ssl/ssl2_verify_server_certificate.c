/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C1660). */
typedef struct CertKeyPair {
    void *x509;
    void *pkey;
} CertKeyPair;
typedef struct SessionCert {
    u8 pad0[4];
    CertKeyPair *peer_key;
    u8 pad8[0x40 - 0x8];
    CertKeyPair peer_pkeys[1];
} SessionCert;
typedef struct Type4 {
    u8 pad0[0x90];
    void *sess_cert;
} Type4;
typedef struct Type5 {
    u8 pad0[0x80];
    void (*cb)(void *, s32, s32, void *);
    void *arg;
} Type5;
typedef struct Type6 {
    s32 type;
} Type6;
typedef struct SslConnection {
    u8 pad0[0xB0];
    Type4 *session;
    s32 verify_mode;
    u8 padB8[0xC4 - 0xB8];
    void (*cb)(void *, s32, s32, void *);
    void *arg;
    u8 padCC[0xDC - 0xCC];
    Type5 *ctx;
} SslConnection;

extern void *ssl_dispatch_cert_decode(void *, u8 **, long);
extern void *sk_new(void *);
extern s32 sk_push(void *, void *);
extern s32 ssl_verify_peer_chain(SslConnection *, void *);
extern SessionCert *ssl_cert_new(void);
extern void ssl_cert_free(void *);
extern Type6 *ssl_dispatch_public_key(void *);
extern s32 ssl_set_peer_cert_type(SessionCert *, s32);
extern void sk_free(void *);
extern void ssl_dispatch_cert_free(void *);

/* Decodes the server certificate, verifies it and stores it and its public key on the session.
   Returns 1 on success, 0 or -1 on failure. */
s32 ssl2_verify_server_certificate(SslConnection *ssl, s32 a1, s32 certificate_length, u8 *certificate_data) {
    void (*cb)(void *, s32, s32, void *) = 0;
    void *cb_arg = 0;
    void *chain = 0;
    void *certificate = 0;
    Type6 *public_key;
    SessionCert *session_cert;
    s32 result = 0;
    s32 verified;

    if (ssl->cb != 0) {
        cb = ssl->cb;
        cb_arg = ssl->arg;
    } else if (ssl->ctx->cb != 0) {
        cb = ssl->ctx->cb;
        cb_arg = ssl->ctx->arg;
    }

    certificate = ssl_dispatch_cert_decode(0, &certificate_data, certificate_length);
    if (certificate == 0) {
        if (cb != 0) {
            cb(ssl, 0x4004, 0, cb_arg);
        }
        ERR_put_error(0x14, 0x7E, 0x80B, 0, 0);
        goto err;
    }

    chain = sk_new(0);
    if (chain == 0 || !sk_push(chain, certificate)) {
        if (cb != 0) {
            cb(ssl, 0x4004, 0, cb_arg);
        }
        ERR_put_error(0x14, 0x7E, 0x21, 0, 0);
        goto err;
    }

    verified = ssl_verify_peer_chain(ssl, chain);
    if (ssl->verify_mode != 0 && verified == 0) {
        if (cb != 0) {
            cb(ssl, 0x4004, 0, cb_arg);
        }
        ERR_put_error(0x14, 0x7E, 0x86, 0, 0);
        goto err;
    }

    session_cert = ssl_cert_new();
    if (session_cert == 0) {
        result = -1;
        goto err;
    }
    if (ssl->session->sess_cert != 0) {
        ssl_cert_free(ssl->session->sess_cert);
    }
    ssl->session->sess_cert = session_cert;

    session_cert->peer_pkeys[0].x509 = certificate;
    session_cert->peer_key = &session_cert->peer_pkeys[0];

    public_key = ssl_dispatch_public_key(certificate);
    certificate = 0;
    if (public_key == 0) {
        if (cb != 0) {
            cb(ssl, 0x4004, 0, cb_arg);
        }
        ERR_put_error(0x14, 0x7E, 0xED, 0, 0);
        goto err;
    }
    if (public_key->type != 6) {
        if (cb != 0) {
            cb(ssl, 0x4004, 0, cb_arg);
        }
        ERR_put_error(0x14, 0x7E, 0xD2, 0, 0);
        goto err;
    }
    result = ssl_set_peer_cert_type(session_cert, 1) != 0;

err:
    if (chain != 0) {
        sk_free(chain);
    }
    if (certificate != 0) {
        ssl_dispatch_cert_free(certificate);
    }
    return result;
}
