/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004C63A8. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef void (*Cb)(void *, s32, s32);

typedef struct {
    u8 pad0[0x10];
    s64 algorithms;
} CIPHER;

typedef struct {
    s64 flags;
    s32 delay_buf_pop_ret;
    u8 padC[0x100 - 0xC];
    s32 change_cipher_spec;
    u8 pad104[0x15C - 0x104];
    CIPHER *new_cipher;
    u8 pad160[0x4];
    s32 next_state;
    s32 reuse_message;
    s32 cert_req;
} Ssl3State;

typedef struct {
    u8 pad0[0x8];
    s32 (*setup_key_block)(void *);
    u8 padC[0x4];
    s32 (*change_cipher_state)(void *, s32);
    u8 pad14[0xC];
    char client_finished_label[0x14];
    s32 client_finished_label_len;
} Ssl3Method;

typedef struct {
    u8 pad0[0x54];
    Ssl3Method *ssl3_enc;
} METHOD;

typedef struct {
    u8 pad0[0xAC];
    CIPHER *cipher;
} SESS;

typedef struct {
    u8 pad0[0x4C];
    s32 sess_connect;
    s32 sess_connect_renegotiate;
    s32 sess_connect_good;
    u8 pad58[0x70 - 0x58];
    s32 sess_hit;
    u8 pad74[0x7C - 0x74];
    Cb info_callback;
} CTX;

typedef struct {
    s32 version;
    s32 type;
    METHOD *method;
    void *rbio;
    void *wbio;
    void *bbio;
    s32 rwstate;
    s32 in_handshake;
    void *handshake_func;
    s32 server;
    s32 new_session;
    s32 shutdown;
    s32 state;
    s32 prev_state;
    u8 pad38[0x4];
    void *init_buf;
    s32 init_num;
    u8 pad44[0x10];
    Ssl3State *s3;
    u8 pad58[0x4];
    s32 hit;
    u8 pad60[0xB0 - 0x60];
    SESS *session;
    u8 padB4[0xC];
    Cb info_callback;
    u8 padC4[0xDC - 0xC4];
    CTX *ctx;
    s32 nbio;
    u8 padE4[0x100 - 0xE4];
    s64 options;
} SSL;

extern s32 crypto_random_get_method(void);
extern void crypto_random_reseed(s32, s32);
extern void err_clear_error(void);
extern s32 *libc_errno_ptr(void);
extern s32 ssl3_client_hello(SSL *);
extern void *bio_push(void *, void *);
extern s32 ssl3_get_server_certificate_ntsc(SSL *);
extern s32 ssl3_get_certificate_request_ntsc(SSL *);
extern s32 ssl3_send_client_certificate_ntsc(SSL *);
extern s32 ssl3_send_cert_verify(SSL *);
extern s32 ssl3_send_finished(SSL *, s32, s32, char *, s32);
extern void *buf_mem_new(void);
extern s32 buf_mem_grow(void *, s32);
extern s32 ssl3_setup_buffers_ntsc(SSL *);
extern s32 ssl_init_buffering_ntsc(SSL *, s32);
extern s32 ssl3_init_finished_hashes(SSL *);
extern s32 ssl3_get_server_hello_ntsc(SSL *);
extern s32 ssl3_get_key_exchange(SSL *);
extern s32 ssl3_check_cert_and_algorithm(SSL *);
extern s32 ssl3_get_server_done_ntsc(SSL *);
extern s32 ssl3_send_client_key_exchange(SSL *);
extern s32 ssl3_send_change_cipher_spec(SSL *, s32, s32);
extern s32 ssl3_get_finished(SSL *, s32, s32);
extern long bio_ctrl(void *, s32, long, void *);
extern void ssl3_cleanup_key_block_ntsc(SSL *);
extern void buf_mem_free(void *);
extern void ssl_free_buffering_ntsc(SSL *);
extern void ssl_update_cache(SSL *, s32);
extern s32 SSL_connect();
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 bio_write_flag(void *);

/* Runs the SSL 3 client handshake state machine until it completes or an I/O step cannot
   continue. Returns 1 on success and the failing step's result otherwise, reporting progress
   through the info callback. */
s32 ssl3_connect(SSL *ssl) {
    void *buf;
    long pending;
    Cb info_callback;
    s32 ret = -1;
    s32 new_state, state, skip_flush = 0;

    crypto_random_reseed(crypto_random_get_method(), 2);
    err_clear_error();
    *libc_errno_ptr() = 0;

    if (ssl->info_callback != 0) {
        info_callback = ssl->info_callback;
    } else {
        info_callback = ssl->ctx->info_callback;
    }

    ssl->in_handshake++;

    for (;;) {
        state = ssl->state;

        switch (ssl->state) {
        case 0x3004:
            ssl->new_session = 1;
            ssl->state = 0x1000;
            ssl->ctx->sess_connect_renegotiate++;
        case 0x4000:
        case 0x1000:
        case 0x5000:
        case 0x1003:
            ssl->server = 0;
            if (info_callback != 0) {
                info_callback(ssl, 0x10, 1);
            }
            ssl->type = 0x1000;
            if (ssl->init_buf == 0) {
                if ((buf = buf_mem_new()) == 0) {
                    ret = -1;
                    goto end;
                }
                if (!buf_mem_grow(buf, 0x800)) {
                    ret = -1;
                    goto end;
                }
                ssl->init_buf = buf;
            }
            if (!ssl3_setup_buffers_ntsc(ssl)) {
                ret = -1;
                goto end;
            }
            if (!ssl_init_buffering_ntsc(ssl, 0)) {
                ret = -1;
                goto end;
            }
            if (!ssl3_init_finished_hashes(ssl)) {
                ret = -1;
                goto end;
            }
            ssl->state = 0x1110;
            ssl->ctx->sess_connect++;
            ssl->init_num = 0;
            break;

        case 0x1110:
        case 0x1111:
            ssl->shutdown = 0;
            ret = ssl3_client_hello(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x1120;
            ssl->init_num = 0;
            if (ssl->bbio != ssl->wbio) {
                ssl->wbio = bio_push(ssl->bbio, ssl->wbio);
            }
            break;

        case 0x1120:
        case 0x1121:
            ret = ssl3_get_server_hello_ntsc(ssl);
            if (ret <= 0) {
                goto end;
            }
            if (ssl->hit) {
                ssl->state = 0x11D0;
            } else {
                ssl->state = 0x1130;
            }
            ssl->init_num = 0;
            break;

        case 0x1130:
        case 0x1131:
            if (!(ssl->s3->new_cipher->algorithms & 0x100)) {
                ret = ssl3_get_server_certificate_ntsc(ssl);
                if (ret <= 0) {
                    goto end;
                }
            } else {
                skip_flush = 1;
            }
            ssl->state = 0x1140;
            ssl->init_num = 0;
            break;

        case 0x1140:
        case 0x1141:
            ret = ssl3_get_key_exchange(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x1150;
            ssl->init_num = 0;
            if (!ssl3_check_cert_and_algorithm(ssl)) {
                ret = -1;
                goto end;
            }
            break;

        case 0x1150:
        case 0x1151:
            ret = ssl3_get_certificate_request_ntsc(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x1160;
            ssl->init_num = 0;
            break;

        case 0x1160:
        case 0x1161:
            ret = ssl3_get_server_done_ntsc(ssl);
            if (ret <= 0) {
                goto end;
            }
            if (ssl->s3->cert_req) {
                ssl->state = 0x1170;
            } else {
                ssl->state = 0x1180;
            }
            ssl->init_num = 0;
            break;

        case 0x1170:
        case 0x1171:
        case 0x1172:
            ret = ssl3_send_client_certificate_ntsc(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x1180;
            ssl->init_num = 0;
            break;

        case 0x1180:
        case 0x1181:
            ret = ssl3_send_client_key_exchange(ssl);
            if (ret <= 0) {
                goto end;
            }
            if (ssl->s3->cert_req == 1) {
                ssl->state = 0x1190;
            } else {
                ssl->state = 0x11A0;
                ssl->s3->change_cipher_spec = 0;
            }
            ssl->init_num = 0;
            break;

        case 0x1190:
        case 0x1191:
            ret = ssl3_send_cert_verify(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x11A0;
            ssl->init_num = 0;
            ssl->s3->change_cipher_spec = 0;
            break;

        case 0x11A0:
        case 0x11A1:
            ret = ssl3_send_change_cipher_spec(ssl, 0x11A0, 0x11A1);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x11B0;
            ssl->init_num = 0;
            ssl->session->cipher = ssl->s3->new_cipher;
            if (!ssl->method->ssl3_enc->setup_key_block(ssl)) {
                ret = -1;
                goto end;
            }
            if (!ssl->method->ssl3_enc->change_cipher_state(ssl, 0x12)) {
                ret = -1;
                goto end;
            }
            break;

        case 0x11B0:
        case 0x11B1:
            ret = ssl3_send_finished(ssl, 0x11B0, 0x11B1,
                                    ssl->method->ssl3_enc->client_finished_label,
                                    ssl->method->ssl3_enc->client_finished_label_len);
            if (ret <= 0) {
                goto end;
            }
            if (!ssl->nbio) {
                ssl->state = 0x1100;
            }
            ssl->s3->flags &= ~4;
            if (ssl->hit) {
                if (!ssl->nbio) {
                    ssl->s3->next_state = 3;
                } else {
                    ssl->state = 3;
                }
                if (ssl->options & 0x400000) {
                    ssl->state = 3;
                    ssl->s3->flags |= 4;
                    ssl->s3->delay_buf_pop_ret = 0;
                }
            } else {
                if (!ssl->nbio) {
                    ssl->s3->next_state = 0x11D0;
                } else {
                    ssl->state = 0x11D0;
                }
                if (ssl->options & 0x800000) {
                    ssl->state = 3;
                    ssl->s3->flags |= 0x14;
                    ssl->s3->delay_buf_pop_ret = 0;
                }
            }
            ssl->init_num = 0;
            break;

        case 0x11D0:
        case 0x11D1:
            ret = ssl3_get_finished(ssl, 0x11D0, 0x11D1);
            if (ret <= 0) {
                goto end;
            }
            if (ssl->hit) {
                ssl->state = 0x11A0;
            } else {
                ssl->state = 3;
            }
            ssl->init_num = 0;
            break;

        case 0x1100:
            pending = bio_ctrl(ssl->wbio, 3, 0, 0);
            if (pending > 0) {
                ssl->rwstate = 2;
                pending = (s32)bio_ctrl(ssl->wbio, 0xB, 0, 0);
                if (pending <= 0) {
                    ret = -1;
                    goto end;
                }
                ssl->rwstate = 1;
            }
            if (ssl->nbio) {
                state = ssl->prev_state;
            }
            ssl->state = ssl->s3->next_state;
            break;

        case 3:
            if (!(ssl->s3->flags & 0x10)) {
                ssl3_cleanup_key_block_ntsc(ssl);
                if (ssl->init_buf != 0) {
                    buf_mem_free(ssl->init_buf);
                    ssl->init_buf = 0;
                }
                if (!(ssl->s3->flags & 4)) {
                    ssl_free_buffering_ntsc(ssl);
                }
                ssl->init_num = 0;
                ssl->new_session = 0;
                ssl_update_cache(ssl, 1);
                if (ssl->hit) {
                    ssl->ctx->sess_hit++;
                }
                ssl->ctx->sess_connect_good++;
            }
            ret = 1;
            ssl->handshake_func = SSL_connect;
            if (info_callback != 0) {
                info_callback(ssl, 0x20, 1);
            }
            goto end;

        default:
            ERR_put_error(0x14, 0x84, 0xFF, 0, 0);
            ret = -1;
            goto end;
        }

        if (!ssl->s3->reuse_message && !skip_flush) {
            if (ssl->nbio) {
                ssl->rwstate = 2;
                ret = (s32)bio_ctrl(ssl->wbio, 0xB, 0, 0);
                if (ret <= 0) {
                    if (bio_write_flag(ssl->wbio)) {
                        ssl->s3->next_state = ssl->state;
                        ssl->prev_state = state;
                        ssl->state = 0x1100;
                    }
                    goto end;
                }
                ssl->rwstate = 1;
            }
            if (info_callback != 0 && ssl->state != state) {
                new_state = ssl->state;
                ssl->state = state;
                info_callback(ssl, 0x1001, 1);
                ssl->state = new_state;
            }
        }
        skip_flush = 0;
    }
end:
    if (info_callback != 0) {
        info_callback(ssl, 0x1002, ret);
    }
    ssl->in_handshake--;
    return ret;
}
