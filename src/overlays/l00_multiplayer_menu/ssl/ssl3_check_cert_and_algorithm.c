/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C8950 (src/levels/39_multiplayer_menu/L39_004C8568.c, GPL-3.0), the same code in both games. */

extern void ERR_put_error(s32, s32, s32, s32, s32);
typedef struct {
    void *x509;
    void *privatekey;
} PK_004C8950;
typedef struct {
    s32 peer_cert_type;
    u8 pad4[0x1C];
    void *rsa_a;
    void *rsa_b;
    void *rsa_c;
    void *dh_a;
    void *dh_b;
    u8 pad34[0xC];
    PK_004C8950 peer_pkeys[1];
} SC_004C8950;
typedef struct {
    u8 pad0[0x90];
    SC_004C8950 *sess_cert;
} SESS_004C8950;
typedef struct {
    u8 pad0[0x10];
    long algorithms;
    long algo_strength;
} CIPH_004C8950;
typedef struct {
    u8 pad0[0x15C];
    CIPH_004C8950 *new_cipher;
} S3_004C8950;
typedef struct {
    u8 pad0[0x54];
    S3_004C8950 *s3;
    u8 pad58[0x58];
    SESS_004C8950 *session;
} SSL_004C8950;
extern void *ssl_dispatch_signature_type(void *);
extern void *ssl_dispatch_public_key(void *);
extern s32 ssl_key_capabilities(void *, void *);
extern u32 rsa_size(void *);
extern u32 dh_size(void *);
extern void ssl3_send_alert(SSL_004C8950 *, s32, s32);
/* Checks that the server certificate and temporary keys provide what the chosen cipher needs,
   including the export key size limit. Returns 1 if so; otherwise sends a handshake failure
   alert and returns 0. */
s32 ssl3_check_cert_and_algorithm(SSL_004C8950 *ssl) {
    s32 key_capabilities;
    s32 cert_type;
    long algorithms;
    long algo_strength;
    SC_004C8950 *sess_cert;
    void *rsa = 0;
    void *dh;
    sess_cert = ssl->session->sess_cert;
    if (sess_cert == 0) {
        ERR_put_error(0x14, 0x82, 0x9D, 0, 0);
        return 0;
    }
    algorithms = ssl->s3->new_cipher->algorithms;
    algo_strength = ssl->s3->new_cipher->algo_strength;
    if (algorithms & 0x300) {
        return 1;
    }
    if (algorithms & 0x100000) {
        if ((s32)(algo_strength & 0xFF00) == 0x400) {
            rsa = sess_cert->rsa_c;
        }
        if (rsa == 0) {
            rsa = sess_cert->rsa_b;
        }
        dh = sess_cert->dh_b;
    } else {
        rsa = sess_cert->rsa_a;
        dh = sess_cert->dh_a;
    }
    cert_type = sess_cert->peer_cert_type;
    key_capabilities = ssl_key_capabilities(ssl_dispatch_signature_type(sess_cert->peer_pkeys[cert_type].x509),
                          ssl_dispatch_public_key(sess_cert->peer_pkeys[cert_type].x509));
    if ((algorithms & 0x20) && (key_capabilities & 0x11) != 0x11) {
        ERR_put_error(0x14, 0x82, 0xAA, 0, 0);
        goto f_err;
    } else if ((algorithms & 0x40) && (key_capabilities & 0x12) != 0x12) {
        ERR_put_error(0x14, 0x82, 0xA5, 0, 0);
        goto f_err;
    }
    if ((algorithms & 0x1) && !((key_capabilities & 0x21) == 0x21 || rsa != 0)) {
        ERR_put_error(0x14, 0x82, 0xA9, 0, 0);
        goto f_err;
    }
    if ((algorithms & 0x10) && !((key_capabilities & 0x44) == 0x44 || dh != 0)) {
        ERR_put_error(0x14, 0x82, 0xA3, 0, 0);
        goto f_err;
    } else if ((algorithms & 0x2) && (key_capabilities & 0x104) != 0x104) {
        ERR_put_error(0x14, 0x82, 0xA4, 0, 0);
        goto f_err;
    } else if ((algorithms & 0x4) && (key_capabilities & 0x204) != 0x204) {
        ERR_put_error(0x14, 0x82, 0xA2, 0, 0);
        goto f_err;
    }
    if ((algorithms & 0x100000) && !(key_capabilities & 0x1000)) {
        if (algorithms & 0x1) {
            if (rsa == 0 || rsa_size(rsa) > (s32)(algo_strength & 0xFF00)) {
                ERR_put_error(0x14, 0x82, 0xA7, 0, 0);
                goto f_err;
            }
        } else if (algorithms & 0x16) {
            if (dh == 0 || dh_size(dh) > (s32)(algo_strength & 0xFF00)) {
                ERR_put_error(0x14, 0x82, 0xA6, 0, 0);
                goto f_err;
            }
        } else {
            ERR_put_error(0x14, 0x82, 0xFA, 0, 0);
            goto f_err;
        }
    }
    return 1;
f_err:
    ssl3_send_alert(ssl, 2, 0x28);
    return 0;
}
