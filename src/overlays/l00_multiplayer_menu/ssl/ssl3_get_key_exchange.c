/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C74F8). */
typedef struct SessionCert {
    u8 pad0[0x20];
    void *rsa_a;
    void *rsa_b;
    void *rsa_c;
    void *dh_a;
    void *dh_b;
    u8 pad34[0xC];
    struct {
        void *x509;
        void *privatekey;
    } peer_pkeys[3];
} SessionCert;

typedef struct SslSession {
    u8 pad0[0x90];
    SessionCert *sess_cert;
} SslSession;

typedef struct SslCipher {
    u8 pad0[0x10];
    long algorithms;
    long algo_strength;
} SslCipher;

typedef struct Ssl3State {
    u8 pad0[0x44];
    u8 server_random[0x20];
    u8 client_random[0x20];
    u8 pad84[0x158 - 0x84];
    s32 message_type;
    SslCipher *new_cipher;
    u8 pad160[8];
    s32 reuse_message;
} Ssl3State;

typedef struct BufMem {
    s32 length;
    u8 *data;
} BufMem;

typedef struct SslContext {
    u8 pad0[0x104];
    void *md5;
    void *sha1;
    void *dss1;
} SslContext;

typedef struct Ssl {
    u8 pad0[0x3C];
    BufMem *init_buf;
    u8 pad40[0x54 - 0x40];
    Ssl3State *s3;
    u8 pad58[0xB0 - 0x58];
    void *session;
    u8 padB4[0xDC - 0xB4];
    SslContext *ctx;
    u8 padE0[0x120 - 0xE0];
    long max_cert_list;
    void *md_ctx;
} Ssl;

typedef struct EvpPkey {
    s32 type;
    u8 pad4[8];
    void *rsa;
} EvpPkey;

extern long ssl3_get_message(void *, s32, s32, s32, long, s32 *);
extern void rsa_free(void *);
extern void dh_free(void *);
extern void *ssl_cert_new(void);
extern void *func_L00_005262A8(void);
extern s32 rsa_set_param(void *, s32, void *, s32);
extern void *ssl_dispatch_public_key(void *);
extern void *func_L00_00519010(void);
extern s32 dh_set_param(void *, s32, void *, s32);
extern s32 ssl_key_size(s32 *);
extern s32 func_L00_00519490(void *, void *);
extern void evp_digest_update(void *, void *, s32);
extern void evp_digest_final(void *, void *, s32 *);
extern s32 rsa_public_decrypt(s32, u8 *, u8 *, void *, s32);
extern s32 func_0011A2DC(void *, void *, s32);
extern s32 evp_verify_final(void *, u8 *, s32, void *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl3_send_alert(void *, s32, s32);

/* Reads the ServerKeyExchange message, stores the temporary RSA or DH parameters and checks the
   signature over them with the server's public key. Returns 1 on success. */
s32 ssl3_get_key_exchange(Ssl *ssl) {
    u8 digest[40];
    u8 *params, *cursor, *digest_cursor;
    s32 alert, i, j, param_len, got_message, digests_left;
    long remaining, algorithms, algo_strength;
    EvpPkey *public_key = 0;
    void *tmp_rsa = 0;
    void *tmp_dh = 0;

    remaining = ssl3_get_message(ssl, 0x1140, 0x1141, -1, ssl->max_cert_list ? ssl->max_cert_list : 0x19000, &got_message);
    if (!got_message) {
        return (s32)remaining;
    }
    if (ssl->s3->message_type != 0xC) {
        ssl->s3->reuse_message = 1;
        return 1;
    }

    params = cursor = ssl->init_buf->data;

    if (((SslSession *)ssl->session)->sess_cert != 0) {
        if (((SslSession *)ssl->session)->sess_cert->rsa_a != 0) {
            rsa_free(((SslSession *)ssl->session)->sess_cert->rsa_a);
            ((SslSession *)ssl->session)->sess_cert->rsa_a = 0;
        }
        if (((SslSession *)ssl->session)->sess_cert->rsa_b != 0) {
            rsa_free(((SslSession *)ssl->session)->sess_cert->rsa_b);
            ((SslSession *)ssl->session)->sess_cert->rsa_b = 0;
        }
        if (((SslSession *)ssl->session)->sess_cert->rsa_c != 0) {
            rsa_free(((SslSession *)ssl->session)->sess_cert->rsa_c);
            ((SslSession *)ssl->session)->sess_cert->rsa_c = 0;
        }
        if (((SslSession *)ssl->session)->sess_cert->dh_a != 0) {
            dh_free(((SslSession *)ssl->session)->sess_cert->dh_a);
            ((SslSession *)ssl->session)->sess_cert->dh_a = 0;
        }
        if (((SslSession *)ssl->session)->sess_cert->dh_b != 0) {
            dh_free(((SslSession *)ssl->session)->sess_cert->dh_b);
            ((SslSession *)ssl->session)->sess_cert->dh_b = 0;
        }
    } else {
        ((SslSession *)ssl->session)->sess_cert = ssl_cert_new();
    }

    param_len = 0;
    algorithms = ssl->s3->new_cipher->algorithms;
    algo_strength = ssl->s3->new_cipher->algo_strength;

    if (algorithms & 0x1) {
        tmp_rsa = func_L00_005262A8();
        if (tmp_rsa == 0) {
            ERR_put_error(0x14, 0x8D, 0x21, 0, 0);
            goto err;
        }
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len = i + 2;
        if (param_len > remaining) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x79, 0, 0);
            goto f_err;
        }
        if (!rsa_set_param(tmp_rsa, 0x10, cursor, i)) {
            ERR_put_error(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len += i + 2;
        if (param_len > remaining) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x78, 0, 0);
            goto f_err;
        }
        if (!rsa_set_param(tmp_rsa, 0x11, cursor, i)) {
            ERR_put_error(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        remaining -= param_len;

        if (algorithms & 0x20) {
            public_key = ssl_dispatch_public_key(((SslSession *)ssl->session)->sess_cert->peer_pkeys[0].x509);
        } else {
            ERR_put_error(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
        if (algorithms & 0x100000) {
            if ((s32)(algo_strength & 0xFF00) == 0x400) {
                ((SslSession *)ssl->session)->sess_cert->rsa_c = tmp_rsa;
            } else {
                ((SslSession *)ssl->session)->sess_cert->rsa_b = tmp_rsa;
            }
        } else {
            ((SslSession *)ssl->session)->sess_cert->rsa_a = tmp_rsa;
        }
        tmp_rsa = 0;
    } else if (algorithms & 0x10) {
        tmp_dh = func_L00_00519010();
        if (tmp_dh == 0) {
            ERR_put_error(0x14, 0x8D, 0x805, 0, 0);
            goto err;
        }
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len = i + 2;
        if (param_len > remaining) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x6E, 0, 0);
            goto f_err;
        }
        if (dh_set_param(tmp_dh, 1, cursor, i)) {
            ERR_put_error(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len += i + 2;
        if (param_len > remaining) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x6C, 0, 0);
            goto f_err;
        }
        if (dh_set_param(tmp_dh, 2, cursor, i)) {
            ERR_put_error(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len += i + 2;
        if (param_len > remaining) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x6D, 0, 0);
            goto f_err;
        }
        if (dh_set_param(tmp_dh, 3, cursor, i)) {
            ERR_put_error(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        remaining -= param_len;

        if (algorithms & 0x20) {
            public_key = ssl_dispatch_public_key(((SslSession *)ssl->session)->sess_cert->peer_pkeys[0].x509);
        }
        if (algorithms & 0x40) {
            public_key = ssl_dispatch_public_key(((SslSession *)ssl->session)->sess_cert->peer_pkeys[2].x509);
        }
        if (algorithms & 0x100000) {
            ((SslSession *)ssl->session)->sess_cert->dh_b = tmp_dh;
        } else {
            ((SslSession *)ssl->session)->sess_cert->dh_a = tmp_dh;
        }
        tmp_dh = 0;
    } else if (algorithms & 0x6) {
        alert = 0x2F;
        ERR_put_error(0x14, 0x8D, 0xEB, 0, 0);
        goto f_err;
    }
    if (algorithms & 0x80) {
        alert = 0x28;
        ERR_put_error(0x14, 0x8D, 0xEB, 0, 0);
        goto f_err;
    }

    if (public_key != 0) {
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        remaining -= 2;
        j = ssl_key_size((s32 *)public_key);
        if (i != remaining || remaining > j || remaining <= 0) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x108, 0, 0);
            goto f_err;
        }
        if (public_key->type == 6) {
            j = 0;
            digest_cursor = digest;
            for (digests_left = 2; digests_left > 0; digests_left--) {
                if (!func_L00_00519490(ssl->md_ctx, digests_left == 2 ? ssl->ctx->md5 : ssl->ctx->sha1)) {
                    alert = 0x50;
                    goto f_err;
                }
                evp_digest_update(ssl->md_ctx, ssl->s3->client_random, 0x20);
                evp_digest_update(ssl->md_ctx, ssl->s3->server_random, 0x20);
                evp_digest_update(ssl->md_ctx, params, param_len);
                evp_digest_final(ssl->md_ctx, digest_cursor, &i);
                digest_cursor += i;
                j += i;
            }
            i = rsa_public_decrypt(remaining, cursor, cursor, public_key->rsa, 1);
            if (i <= 0) {
                alert = 0x33;
                ERR_put_error(0x14, 0x8D, 0x76, 0, 0);
                goto f_err;
            }
            if (j != i || func_0011A2DC(cursor, digest, i) != 0) {
                alert = 0x33;
                ERR_put_error(0x14, 0x8D, 0x7B, 0, 0);
                goto f_err;
            }
        } else if (public_key->type == 0x74) {
            if (!func_L00_00519490(ssl->md_ctx, ssl->ctx->dss1)) {
                ERR_put_error(0x14, 0x8D, 0x806, 0, 0);
                alert = 0x50;
                goto f_err;
            }
            evp_digest_update(ssl->md_ctx, ssl->s3->client_random, 0x20);
            evp_digest_update(ssl->md_ctx, ssl->s3->server_random, 0x20);
            evp_digest_update(ssl->md_ctx, params, param_len);
            if (evp_verify_final(ssl->md_ctx, cursor, remaining, public_key) <= 0) {
                alert = 0x33;
                ERR_put_error(0x14, 0x8D, 0x7B, 0, 0);
                goto f_err;
            }
        } else {
            ERR_put_error(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
    } else {
        if (!(algorithms & 0x100)) {
            ERR_put_error(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
        if (remaining != 0) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x99, 0, 0);
            goto f_err;
        }
    }
    return 1;
f_err:
    ssl3_send_alert(ssl, 2, alert);
err:
    if (tmp_dh != 0) {
        dh_free(tmp_dh);
    }
    return -1;
}
