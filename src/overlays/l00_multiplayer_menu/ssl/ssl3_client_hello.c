/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C6BA0). */
/* OpenSSL ssl3_client_hello (s3_clnt.c) */
typedef struct {
    s32 ssl_version;
    u8 pad4[0x40];
    u32 session_id_length;
    u8 session_id[0x20];
    u8 pad68[0x24];
    s32 not_resumable;
} SslSession;

typedef struct {
    u8 pad0[0x64];
    u8 client_random[0x20];
} Ssl3State;

typedef struct {
    s32 length;
    u8 *data;
} BufMem;

typedef struct {
    s32 version;
    u8 pad4[0x24];
    s32 new_session;
    u8 pad2C[0x4];
    s32 state;
    u8 pad34[0x8];
    BufMem *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    Ssl3State *s3;
    u8 pad58[0x58];
    SslSession *session;
    u8 padB4[0x58];
    s32 client_version;
} Ssl;

extern void *libc_memcpy(void *, const void *, unsigned int);
extern s32 ssl_get_new_session(Ssl *, s32);
extern s32 ssl_time_new(void);
extern s32 ssl_time_format(s32, s32, u8 *, s32);
extern s32 crypto_random_get_method(void);
extern void crypto_random_bytes(s32, u8 *, s32);
extern void crypto_free_level(s32);
extern void *ssl_get_ciphers(Ssl *);
extern s32 ssl_encode_cipher_list(Ssl *, void *, u8 *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl3_do_write(Ssl *, s32);

/* Builds the ClientHello message (version, random, session id, cipher list, null compression) in
   the init buffer and writes it. */
s32 ssl3_client_hello(Ssl *ssl) {
    u8 *message;
    u8 *cursor;
    u8 *body;
    s32 length;
    unsigned long body_len;
    s32 time_source;
    Ssl3State *s3;

    message = ssl->init_buf->data;
    if (ssl->state == 0x1110) {
        if (ssl->session == 0 || ssl->session->ssl_version != ssl->version ||
            ssl->session->not_resumable) {
            if (!ssl_get_new_session(ssl, 0)) {
                goto err;
            }
        }
        body = message + 4;
        s3 = ssl->s3;
        cursor = s3->client_random;
        time_source = ssl_time_new();
        ssl_time_format(time_source, 3, cursor, 8);
        cursor[0] = cursor[4];
        cursor[1] = cursor[5];
        cursor[2] = cursor[6];
        cursor[3] = cursor[7];
        cursor += 4;
        crypto_random_bytes(crypto_random_get_method(), cursor, 0x1C);
        crypto_free_level(time_source);

        cursor = body;
        *(cursor++) = ssl->version >> 8;
        *(cursor++) = ssl->version;
        ssl->client_version = ssl->version;

        memcpy(cursor, ssl->s3->client_random, 0x20);
        cursor += 0x20;

        if (ssl->new_session) {
            length = 0;
        } else {
            length = ssl->session->session_id_length;
        }
        *(cursor++) = length;
        if (length != 0) {
            libc_memcpy(cursor, ssl->session->session_id, length);
            cursor += length;
        }

        length = ssl_encode_cipher_list(ssl, ssl_get_ciphers(ssl), &cursor[2]);
        if (length == 0) {
            ERR_put_error(0x14, 0x83, 0xB5, 0, 0);
            goto err;
        }
        cursor[0] = length >> 8;
        cursor[1] = length;
        cursor += 2;
        cursor += length;

        *(cursor++) = 1;
        *(cursor++) = 0;

        body_len = cursor - body;
        body = message;
        *(body++) = 1;
        (body[0] = (u8)((body_len >> 16) & 0xff), body[1] = (u8)((body_len >> 8) & 0xff),
         body[2] = (u8)(body_len & 0xff)), body += 3;

        ssl->state = 0x1111;
        ssl->init_num = cursor - message;
        ssl->init_off = 0;
    }
    return ssl3_do_write(ssl, 0x16);
err:
    return -1;
}
