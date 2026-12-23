/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004C63A8. */
#include "common.h"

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
} S3;

typedef struct {
    u8 pad0[0x8];
    s32 (*setup_key_block)(void *);
    u8 padC[0x4];
    s32 (*change_cipher_state)(void *, s32);
    u8 pad14[0xC];
    char client_finished_label[0x14];
    s32 client_finished_label_len;
} ENC;

typedef struct {
    u8 pad0[0x54];
    ENC *ssl3_enc;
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
    S3 *s3;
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

extern s32 func_L00_00520E90(void);
extern void func_L00_00520E58(s32, s32);
extern void func_L00_00519EC8(void);
extern s32 *func_0011A1A0(void);
extern s32 func_L00_005029A0(SSL *);
extern void *func_L00_00516D40(void *, void *);
extern s32 func_L00_00502EF8(SSL *);
extern s32 func_L00_00503AD0(SSL *);
extern s32 func_L00_00504548(SSL *);
extern s32 func_L00_00504368(SSL *);
extern s32 func_L00_00526CD8(SSL *, s32, s32, char *, s32);
extern void *func_L00_00516F10(void);
extern s32 func_L00_00516FC0(void *, s32);
extern s32 func_L00_004FDFE0(SSL *);
extern s32 func_L00_00500B48(SSL *, s32);
extern s32 func_L00_004FE1A0(SSL *);
extern s32 func_L00_00502C08(SSL *);
extern s32 func_L00_005032F8(SSL *);
extern s32 func_L00_00504750(SSL *);
extern s32 func_L00_00503E88(SSL *);
extern s32 func_L00_00503F10(SSL *);
extern s32 func_L00_00526EB0(SSL *, s32, s32);
extern s32 func_L00_00526DA8(SSL *, s32, s32);
extern long func_L00_00516C48(void *, s32, long, void *);
extern void func_L00_00527D88(SSL *);
extern void func_L00_00516F68(void *);
extern void func_L00_00500C68(SSL *);
extern void func_L00_005005F8(SSL *, s32);
extern s32 func_L00_004FFAC0();
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_004F7260(void *);

s32 func_L00_005021A8(SSL *s) {
    void *buf;
    long num1;
    Cb cb;
    s32 ret = -1;
    s32 new_state, state, skip = 0;

    func_L00_00520E58(func_L00_00520E90(), 2);
    func_L00_00519EC8();
    *func_0011A1A0() = 0;

    if (s->info_callback != 0) {
        cb = s->info_callback;
    } else {
        cb = s->ctx->info_callback;
    }

    s->in_handshake++;

    for (;;) {
        state = s->state;

        switch (s->state) {
        case 0x3004:
            s->new_session = 1;
            s->state = 0x1000;
            s->ctx->sess_connect_renegotiate++;
        case 0x4000:
        case 0x1000:
        case 0x5000:
        case 0x1003:
            s->server = 0;
            if (cb != 0) {
                cb(s, 0x10, 1);
            }
            s->type = 0x1000;
            if (s->init_buf == 0) {
                if ((buf = func_L00_00516F10()) == 0) {
                    ret = -1;
                    goto end;
                }
                if (!func_L00_00516FC0(buf, 0x800)) {
                    ret = -1;
                    goto end;
                }
                s->init_buf = buf;
            }
            if (!func_L00_004FDFE0(s)) {
                ret = -1;
                goto end;
            }
            if (!func_L00_00500B48(s, 0)) {
                ret = -1;
                goto end;
            }
            if (!func_L00_004FE1A0(s)) {
                ret = -1;
                goto end;
            }
            s->state = 0x1110;
            s->ctx->sess_connect++;
            s->init_num = 0;
            break;

        case 0x1110:
        case 0x1111:
            s->shutdown = 0;
            ret = func_L00_005029A0(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = 0x1120;
            s->init_num = 0;
            if (s->bbio != s->wbio) {
                s->wbio = func_L00_00516D40(s->bbio, s->wbio);
            }
            break;

        case 0x1120:
        case 0x1121:
            ret = func_L00_00502C08(s);
            if (ret <= 0) {
                goto end;
            }
            if (s->hit) {
                s->state = 0x11D0;
            } else {
                s->state = 0x1130;
            }
            s->init_num = 0;
            break;

        case 0x1130:
        case 0x1131:
            if (!(s->s3->new_cipher->algorithms & 0x100)) {
                ret = func_L00_00502EF8(s);
                if (ret <= 0) {
                    goto end;
                }
            } else {
                skip = 1;
            }
            s->state = 0x1140;
            s->init_num = 0;
            break;

        case 0x1140:
        case 0x1141:
            ret = func_L00_005032F8(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = 0x1150;
            s->init_num = 0;
            if (!func_L00_00504750(s)) {
                ret = -1;
                goto end;
            }
            break;

        case 0x1150:
        case 0x1151:
            ret = func_L00_00503AD0(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = 0x1160;
            s->init_num = 0;
            break;

        case 0x1160:
        case 0x1161:
            ret = func_L00_00503E88(s);
            if (ret <= 0) {
                goto end;
            }
            if (s->s3->cert_req) {
                s->state = 0x1170;
            } else {
                s->state = 0x1180;
            }
            s->init_num = 0;
            break;

        case 0x1170:
        case 0x1171:
        case 0x1172:
            ret = func_L00_00504548(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = 0x1180;
            s->init_num = 0;
            break;

        case 0x1180:
        case 0x1181:
            ret = func_L00_00503F10(s);
            if (ret <= 0) {
                goto end;
            }
            if (s->s3->cert_req == 1) {
                s->state = 0x1190;
            } else {
                s->state = 0x11A0;
                s->s3->change_cipher_spec = 0;
            }
            s->init_num = 0;
            break;

        case 0x1190:
        case 0x1191:
            ret = func_L00_00504368(s);
            if (ret <= 0) {
                goto end;
            }
            s->state = 0x11A0;
            s->init_num = 0;
            s->s3->change_cipher_spec = 0;
            break;

        case 0x11A0:
        case 0x11A1:
            ret = func_L00_00526EB0(s, 0x11A0, 0x11A1);
            if (ret <= 0) {
                goto end;
            }
            s->state = 0x11B0;
            s->init_num = 0;
            s->session->cipher = s->s3->new_cipher;
            if (!s->method->ssl3_enc->setup_key_block(s)) {
                ret = -1;
                goto end;
            }
            if (!s->method->ssl3_enc->change_cipher_state(s, 0x12)) {
                ret = -1;
                goto end;
            }
            break;

        case 0x11B0:
        case 0x11B1:
            ret = func_L00_00526CD8(s, 0x11B0, 0x11B1,
                                    s->method->ssl3_enc->client_finished_label,
                                    s->method->ssl3_enc->client_finished_label_len);
            if (ret <= 0) {
                goto end;
            }
            if (!s->nbio) {
                s->state = 0x1100;
            }
            s->s3->flags &= ~4;
            if (s->hit) {
                if (!s->nbio) {
                    s->s3->next_state = 3;
                } else {
                    s->state = 3;
                }
                if (s->options & 0x400000) {
                    s->state = 3;
                    s->s3->flags |= 4;
                    s->s3->delay_buf_pop_ret = 0;
                }
            } else {
                if (!s->nbio) {
                    s->s3->next_state = 0x11D0;
                } else {
                    s->state = 0x11D0;
                }
                if (s->options & 0x800000) {
                    s->state = 3;
                    s->s3->flags |= 0x14;
                    s->s3->delay_buf_pop_ret = 0;
                }
            }
            s->init_num = 0;
            break;

        case 0x11D0:
        case 0x11D1:
            ret = func_L00_00526DA8(s, 0x11D0, 0x11D1);
            if (ret <= 0) {
                goto end;
            }
            if (s->hit) {
                s->state = 0x11A0;
            } else {
                s->state = 3;
            }
            s->init_num = 0;
            break;

        case 0x1100:
            num1 = func_L00_00516C48(s->wbio, 3, 0, 0);
            if (num1 > 0) {
                s->rwstate = 2;
                num1 = (s32)func_L00_00516C48(s->wbio, 0xB, 0, 0);
                if (num1 <= 0) {
                    ret = -1;
                    goto end;
                }
                s->rwstate = 1;
            }
            if (s->nbio) {
                state = s->prev_state;
            }
            s->state = s->s3->next_state;
            break;

        case 3:
            if (!(s->s3->flags & 0x10)) {
                func_L00_00527D88(s);
                if (s->init_buf != 0) {
                    func_L00_00516F68(s->init_buf);
                    s->init_buf = 0;
                }
                if (!(s->s3->flags & 4)) {
                    func_L00_00500C68(s);
                }
                s->init_num = 0;
                s->new_session = 0;
                func_L00_005005F8(s, 1);
                if (s->hit) {
                    s->ctx->sess_hit++;
                }
                s->ctx->sess_connect_good++;
            }
            ret = 1;
            s->handshake_func = func_L00_004FFAC0;
            if (cb != 0) {
                cb(s, 0x20, 1);
            }
            goto end;

        default:
            func_L00_004F84C8(0x14, 0x84, 0xFF, 0, 0);
            ret = -1;
            goto end;
        }

        if (!s->s3->reuse_message && !skip) {
            if (s->nbio) {
                s->rwstate = 2;
                ret = (s32)func_L00_00516C48(s->wbio, 0xB, 0, 0);
                if (ret <= 0) {
                    if (func_L00_004F7260(s->wbio)) {
                        s->s3->next_state = s->state;
                        s->prev_state = state;
                        s->state = 0x1100;
                    }
                    goto end;
                }
                s->rwstate = 1;
            }
            if (cb != 0 && s->state != state) {
                new_state = s->state;
                s->state = state;
                cb(s, 0x1001, 1);
                s->state = new_state;
            }
        }
        skip = 0;
    }
end:
    if (cb != 0) {
        cb(s, 0x1002, ret);
    }
    s->in_handshake--;
    return ret;
}
