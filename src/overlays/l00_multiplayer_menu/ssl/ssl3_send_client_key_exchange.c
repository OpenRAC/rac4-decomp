/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C8110). */
typedef struct {
    s32 ssl_version;
    u8 pad4[0x40];
    u32 session_id_length;
    u8 session_id[0x20];
    u8 pad68[0x24];
    s32 not_resumable;
} SslSessionRecord;
typedef struct {
    u8 pad0[0x64];
    u8 client_random[0x20];
} Ssl3State;
typedef struct {
    s32 length;
    u8 *data;
} MessageBuffer;
typedef struct {
    s32 version;
    u8 pad4[0x24];
    s32 new_session;
    u8 pad2C[0x4];
    s32 state;
    u8 pad34[0x8];
    MessageBuffer *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    Ssl3State *s3;
    u8 pad58[0x58];
    SslSessionRecord *session;
    u8 padB4[0x58];
    s32 client_version;
} SslConnection;

/* OpenSSL ssl3_send_client_key_exchange-like (RSA and DH branches) */
typedef struct { s32 type; u8 pad4[8]; void *rsa; } EvpPkey;
typedef struct { u8 pad0[0x20]; void *f20; void *f24; void *f28; void *f2C; void *f30; u8 pad34[0xC]; void *f40; } SessionCert;
typedef struct { u8 pad0[0x10]; s32 master_key_length; u8 master_key[0x7C]; SessionCert *cert; } SslSession;
typedef struct { u8 pad0[0xC]; s32 (*generate_master_secret)(void *, u8 *, u8 *, s32); } Type9;
typedef struct { u8 pad0[0x54]; Type9 *enc; } Type10;
typedef struct { u8 pad0[0x10]; unsigned long algorithms; unsigned long algorithm2; } SslCipher;
typedef struct { u8 pad0[0x15C]; SslCipher *cipher; } Type12;
typedef struct { s32 length; u8 *data; s32 max; } BufMem;
typedef struct {
    s32 version;
    u8 pad4[4];
    Type10 *method;
    u8 pad0C[0x1C];
    s32 new_session;
    u8 pad2C[4];
    s32 state;
    u8 pad34[8];
    BufMem *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    Type12 *s3;
    u8 pad58[0x58];
    SslSession *session;
    u8 padB4[0x4C];
    unsigned long options;
    u8 pad108[4];
    s32 client_version;
} Ssl;

extern void ssl3_send_alert(void *, s32, s32);
extern s32 ssl3_do_write(SslConnection *, s32);
extern void *ssl_dispatch_public_key(void *);
extern s32 crypto_random_get_method(void);
extern void crypto_random_bytes(s32, u8 *, s32);
extern s32 rsa_public_encrypt(s32, u8 *, u8 *, void *, s32);
extern void *dhparams_dup(void *);
extern s32 dh_generate_key(void *);
extern s32 dh_get_param(void *, s32, u8 **, s32 *);
extern s32 dh_compute_key(u8 *, s32 *, s32, u8 *, s32, void *);
extern void dh_free(void *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void libc_memset(u8 *, s32, s32);
extern void *libc_memcpy(void *, const void *, u32);

/* Builds the ClientKeyExchange message (an RSA-encrypted premaster secret or a DH public value),
   derives the master secret and writes the message. Returns the write result, or -1 on failure. */
s32 ssl3_send_client_key_exchange(Ssl *ssl) {
    u8 *cursor;
    u8 *message;
    u8 *length_field;
    u8 *dh_value;
    s32 dh_value_len;
    s32 n;
    unsigned long algorithms;
    s32 buffer_size;
    unsigned long algo_strength;
    void *server_dh;
    void *client_dh = 0;
    void *rsa;
    EvpPkey *public_key;
    u8 premaster[0x30];

    if (ssl->state == 0x1180) {
        algorithms = ssl->s3->cipher->algorithms;
        algo_strength = ssl->s3->cipher->algorithm2;
        message = ssl->init_buf->data;
        buffer_size = ssl->init_buf->max;
        cursor = message + 4;
        if (algorithms & 1) {
            if ((algorithms & 0x100000) && (s32)(algo_strength & 0xFF00) == 0x400 && ssl->session->cert->f28 != 0) {
                rsa = ssl->session->cert->f28;
            } else if ((algorithms & 0x100000) && ssl->session->cert->f24 != 0) {
                rsa = ssl->session->cert->f24;
            } else if (!(algorithms & 0x100000) && ssl->session->cert->f20 != 0) {
                rsa = ssl->session->cert->f20;
            } else {
                public_key = (EvpPkey *)ssl_dispatch_public_key(ssl->session->cert->f40);
                if (public_key == 0 || public_key->type != 6 || public_key->rsa == 0) {
                    ERR_put_error(0x14, 0x99, 0x9D, 0, 0);
                    goto err;
                }
                rsa = public_key->rsa;
            }
            length_field = cursor;
            premaster[0] = ssl->client_version >> 8;
            premaster[1] = ssl->client_version;
            crypto_random_bytes(crypto_random_get_method(), &premaster[2], 0x2E);
            ssl->session->master_key_length = 0x30;
            if (ssl->version > 0x300) {
                cursor += 2;
            }
            n = rsa_public_encrypt(0x30, premaster, cursor, rsa, 1);
            if (ssl->options & 0x8000000) {
                cursor[1]++;
            }
            if (ssl->options & 0x10000000) {
                premaster[0] = 0x70;
            }
            if (n <= 0) {
                ERR_put_error(0x14, 0x99, 0x77, 0, 0);
                goto err;
            }
            if (ssl->version > 0x300) {
                length_field[0] = n >> 8;
                length_field[1] = n;
                n += 2;
            }
            ssl->session->master_key_length = ssl->method->enc->generate_master_secret(ssl, ssl->session->master_key, premaster, sizeof(premaster));
            if (ssl->session->master_key_length == 0) {
                goto err;
            }
            libc_memset(premaster, 0, 0x30);
        } else if (algorithms & 0x16) {
            if ((algorithms & 0x100000) && ssl->session->cert->f30 != 0) {
                server_dh = ssl->session->cert->f30;
            } else if (!(algorithms & 0x100000) && ssl->session->cert->f2C != 0) {
                server_dh = ssl->session->cert->f2C;
            } else {
                ssl3_send_alert(ssl, 2, 0x28);
                ERR_put_error(0x14, 0x99, 0xEE, 0, 0);
                goto err;
            }
            client_dh = dhparams_dup(server_dh);
            if (client_dh == 0) {
                ERR_put_error(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            if (dh_generate_key(client_dh) == 0) {
                ERR_put_error(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            dh_get_param(server_dh, 3, &dh_value, &dh_value_len);
            if (dh_compute_key(cursor, &n, buffer_size - (cursor - message), dh_value, dh_value_len, client_dh) <= 0) {
                ERR_put_error(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            ssl->session->master_key_length = ssl->method->enc->generate_master_secret(ssl, ssl->session->master_key, cursor, n);
            if (ssl->session->master_key_length == 0) {
                goto err;
            }
            libc_memset(cursor, 0, n);
            dh_get_param(client_dh, 3, &dh_value, &n);
            cursor[0] = n >> 8;
            cursor[1] = n;
            libc_memcpy(cursor + 2, dh_value, n);
            n += 2;
            dh_free(client_dh);
        } else {
            ssl3_send_alert(ssl, 2, 0x28);
            ERR_put_error(0x14, 0x99, 0x9D, 0, 0);
            goto err;
        }
        *(message++) = 0x10;
        message[0] = n >> 16;
        message[1] = n >> 8;
        message[2] = n;
        ssl->state = 0x1181;
        ssl->init_off = 0;
        ssl->init_num = n + 4;
    }
    return ssl3_do_write((SslConnection *)ssl, 0x16);
err:
    if (client_dh != 0) {
        dh_free(client_dh);
    }
    return -1;
}
