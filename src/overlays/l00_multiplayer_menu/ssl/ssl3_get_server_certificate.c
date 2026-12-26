/* cflags: @ee29 @eeas -O2 -G8 */
/* C adapted from rac3 func_L39_004C70F8 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"


typedef struct { void *f0; void *f4; } CertKeyPair;
typedef struct { s32 f0; u8 *f4; } MessageBuffer;
typedef struct { void *f0; } T4_004C70F8;
typedef struct { char _p0[4]; void *f4; } T22_004C70F8;
typedef struct {
    s32 f0;
    void *f4;
    char _p8[0x40 - 0x8];
    CertKeyPair f40[1];
} SessionCert;
typedef struct {
    char _p0[0x68];
    void *f68;
} O68_004C70F8;
typedef struct {
    char _p0[0x90];
    void *f90;
    void *f94;
} SslSession;
typedef struct {
    char _p0[0x158];
    s32 f158;
    char _p15C[0x168 - 0x15C];
    s32 f168;
} Ssl3State;
typedef struct {
    char _p0[0x3C];
    MessageBuffer *f3C;
    char _p40[0x54 - 0x40];
    Ssl3State *f54;
    char _p58[0xB0 - 0x58];
    void *session;
    s32 fB4;
    char _pB8[0xE8 - 0xB8];
    s64 fE8;
    char _pF0[0x120 - 0xF0];
    s64 f120;
} SslConnection;
extern long ssl3_get_message(void *, s32, s32, s32, long, s32 *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl3_send_alert(void *, s32, s32);
extern void *sk_new(s32);
extern void *ssl_dispatch_cert_decode(s32, u8 **, u64);
extern s32 sk_push(void *, void *);
extern void *ssl_verify_peer_chain(void *, void *);
extern s32 ssl_verify_error_to_alert(s64);
extern void *ssl_cert_new(void);
extern void ssl_cert_free(void *);
extern void *ssl_dispatch_public_key(void *);
extern s32 ssl_missing_key_parameters(void *);
extern s32 ssl_cert_type(void *, void *);
extern void vif_copy_buffer_256(void *);
extern void ssl_dispatch_cert_free(void *);
extern void sk_pop_free(void *, void (*)(void *));
/* Reads the server's certificate chain, verifies it and keeps the leaf certificate and its
   public key type in the session. Returns 1 on success and -1 on failure. */
s32 ssl3_get_server_certificate(SslConnection *ssl) {
    s32 ok;
    s64 message_len;
    s32 result;
    T22_004C70F8 *chain;
    void *cert;
    u8 *cert_end;
    u8 *cursor;
    u64 list_len;
    u64 cert_len;
    u64 i;
    s32 alert;
    SessionCert *sess_cert;
    void *public_key;
    CertKeyPair *slot;
    s32 off;
    CertKeyPair *tab;

    result = -1;
    cert = 0;
    chain = 0;
    cert_len = 0x19000;
    message_len = ssl3_get_message(ssl, 0x1130, 0x1131, -1, ssl->f120 ? ssl->f120 : cert_len, &ok);
    if (ok == 0) {
        return message_len;
    }
    if (ssl->f54->f158 == 0xC) {
        ssl->f54->f168 = 1;
        return 1;
    }
    if (ssl->f54->f158 != 0xB) {
        alert = 0xA;
        ERR_put_error(20, 0x90, 0x72, 0, 0);
        goto fail;
    }
    cursor = ssl->f3C->f4;
    chain = sk_new(0);
    if (chain == 0) {
        ERR_put_error(20, 0x90, 0x21, 0, 0);
        goto cleanup;
    }
    list_len = ((u64)cursor[0] << 16) | ((u64)cursor[1] << 8) | cursor[2];
    cursor += 3;
    if (list_len + 3 != message_len) {
        alert = 0x32;
        ERR_put_error(20, 0x90, 0x9F, 0, 0);
        goto fail;
    }
    for (i = 0; i < list_len; i += 3 + cert_len) {
        cert_len = ((u64)cursor[0] << 16) | ((u64)cursor[1] << 8) | cursor[2];
        cursor += 3;
        if (list_len < cert_len + i + 3) {
            alert = 0x32;
            ERR_put_error(20, 0x90, 0x87, 0, 0);
            goto fail;
        }
        cert_end = cursor;
        cert = ssl_dispatch_cert_decode(0, &cert_end, cert_len);
        if (cert == 0) {
            alert = 0x2A;
            ERR_put_error(20, 0x90, 0x80D, 0, 0);
            goto fail;
        }
        if (cert_end != cursor + (s32)cert_len) {
            alert = 0x32;
            ERR_put_error(20, 0x90, 0x87, 0, 0);
            goto fail;
        }
        if (sk_push(chain, cert) == 0) {
            ERR_put_error(20, 0x90, 0x21, 0, 0);
            goto cleanup;
        }
        cert = 0;
        cursor = cert_end;
    }
    public_key = ssl_verify_peer_chain(ssl, chain);
    if (ssl->fB4 != 0 && public_key == 0) {
        alert = ssl_verify_error_to_alert(ssl->fE8);
        ERR_put_error(20, 0x90, 0x86, 0, 0);
        goto fail;
    }
    sess_cert = ssl_cert_new();
    if (sess_cert == 0) {
        goto cleanup;
    }
    if (((SslSession *)ssl->session)->f90 != 0) {
        ssl_cert_free(((SslSession *)ssl->session)->f90);
    }
    ((SslSession *)ssl->session)->f90 = sess_cert;
    ((O68_004C70F8 *)sess_cert)->f68 = chain;
    cert = ((T4_004C70F8 *)chain->f4)->f0;
    chain = 0;
    public_key = ssl_dispatch_public_key(cert);
    if (public_key == 0 || ssl_missing_key_parameters(public_key) != 0) {
        cert = 0;
        alert = 2;
        ERR_put_error(20, 0x90, 0xEF, 0, 0);
        goto fail;
    }
    alert = ssl_cert_type(cert, public_key);
    if (alert < 0) {
        cert = 0;
        alert = 2;
        ERR_put_error(20, 0x90, 0xF7, 0, 0);
        goto fail;
    }
    sess_cert->f0 = alert;
    vif_copy_buffer_256(cert);
    tab = sess_cert->f40;
    off = alert * 8;
    slot = (CertKeyPair *)((char *)tab + off);
    if (slot->f0 != 0) {
        ssl_dispatch_cert_free(slot->f0);
    }
    slot->f0 = cert;
    sess_cert->f4 = (char *)sess_cert + (off + 0x40);
    if (ssl->session != 0 && ((SslSession *)ssl->session)->f94 != 0) {
        ssl_dispatch_cert_free(((SslSession *)ssl->session)->f94);
    }
    vif_copy_buffer_256(cert);
    result = 1;
    ((SslSession *)ssl->session)->f94 = cert;
    cert = 0;
    goto cleanup;
fail:
    ssl3_send_alert(ssl, 2, alert);
cleanup:
    if (cert != 0) {
        ssl_dispatch_cert_free(cert);
    }
    if (chain != 0) {
        sk_pop_free(chain, ssl_dispatch_cert_free);
    }
    return result;
}
