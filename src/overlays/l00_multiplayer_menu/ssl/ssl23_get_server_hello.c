/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004BF630 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"


typedef struct C_004BF3A0 {
    s32 pad0;
    u8 *buf;
} C_004BF3A0;

typedef struct D_004BF3A0 {
    u8 pad0[0x80];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} D_004BF3A0;

typedef struct R_004BF3A0 {
    u8 pad0[0x64];
    u8 client_random[32];
} R_004BF3A0;

typedef struct S_004BF3A0 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    C_004BF3A0 *c;
    s32 f40;
    s32 f44;
    u8 pad48[0x54 - 0x48];
    R_004BF3A0 *f54;
    u8 pad58[0xC4 - 0x58];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    D_004BF3A0 *fDC;
    u8 padE0[0x100 - 0xE0];
    unsigned long flags;
    u8 pad108[0x10C - 0x108];
    s32 f10C;
} S_004BF3A0;

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

extern void *libc_memcpy(void *, void *, s32);

/* OpenSSL's ssl23_get_server_hello (s23_clnt.c) */
typedef struct S2_004BF630 {
    u8 pad0[0xC];
    s32 ssl2_rollback;
    u8 pad10[0x28 - 0x10];
    s32 rbuf_left;
    s32 rbuf_offs;
    u8 *rbuf;
    u8 pad34[0x6C - 0x34];
    s32 challenge_length;
    u8 challenge[32];
    u8 pad90[0xE0 - 0x90];
    unsigned long write_sequence;
} S2_004BF630;
typedef struct S3_004BF630 {
    u8 pad0[0x64];
    u8 client_random[32];
    u8 pad84[0x8C - 0x84];
    s32 rbuf_left;
    s32 rbuf_offset;
    u8 *rbuf_buf;
} S3_004BF630;
typedef struct X_004BF630 {
    u8 pad0[0x7C];
    void (*info_callback)(void *, s32, s32);
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} X_004BF630;
typedef struct S_004BF630 {
    s32 version;
    u8 pad4[0x8 - 0x4];
    void *method;
    u8 padC[0x18 - 0xC];
    s32 rwstate;
    s32 in_handshake;
    s32 (*handshake_func)(void *);
    u8 pad24[0x30 - 0x24];
    s32 state;
    u8 pad34[0x38 - 0x34];
    s32 rstate;
    void *init_buf;
    s32 init_num;
    u8 pad44[0x48 - 0x44];
    u8 *packet;
    s32 packet_length;
    S2_004BF630 *s2;
    S3_004BF630 *s3;
    u8 pad58[0xC0 - 0x58];
    void (*info_callback)(void *, s32, s32);
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    X_004BF630 *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long options;
    s32 first_packet;
} S_004BF630;
extern s32 ssl23_read_bytes(S_004BF630 *, s32);
extern s32 func_L00_004FDA60(S_004BF630 *);
extern void func_L00_004FDB38(S_004BF630 *);
extern void ssl3_free(S_004BF630 *);
extern s32 func_L00_00516FC0(void *, s32);
extern s32 ssl2_setup_buffers(void *);
extern int ssl2_grow_read_buffer(void *, int);
extern void *func_L00_004FBD90(void);
extern s32 SSL_connect(void *);
extern s32 ssl_init_buffering(S_004BF630 *, s32);
extern void *func_L00_00502050(void);
extern void *func_L00_005083B8(void);
extern s32 ssl_get_new_session(S_004BF630 *, s32);

/* Reads the first bytes of the server reply, picks SSLv2, SSLv3 or TLS from them and switches
   the connection to that method, or records an alert or protocol error. Returns the handshake
   result or -1. */
s32 ssl23_get_server_hello(S_004BF630 *s) {
    u8 buf[8];
    u8 *packet;
    s32 i;
    s32 read_count;
    s32 challenge_length;
    s32 (*cb)(void *, s32, s32, s32) = 0;
    s32 arg = 0;

    if (s->cb) {
        cb = s->cb;
        arg = s->arg;
    } else if (s->ctx->cb) {
        cb = s->ctx->cb;
        arg = s->ctx->arg;
    }
    read_count = ssl23_read_bytes(s, 7);
    if (read_count != 7) {
        return read_count;
    }
    packet = s->packet;
    libc_memcpy(buf, packet, read_count);

    if ((packet[0] & 0x80) && packet[2] == 4 && packet[5] == 0 && packet[6] == 2) {
        if (s->options & 0x1000000) {
            if (cb) {
                cb(s, 0x4004, 0, arg);
            }
            ERR_put_error(0x14, 0x77, 0x102, 0, 0);
            goto err;
        }
        if (s->s2 == 0) {
            if (!func_L00_004FDA60(s)) {
                goto err;
            }
        } else {
            func_L00_004FDB38(s);
        }
        if (s->options & 2) {
            challenge_length = 16;
        } else {
            challenge_length = 32;
        }
        i = (32 < challenge_length) ? 32 : challenge_length;
        s->s2->challenge_length = i;
        libc_memcpy(s->s2->challenge, &s->s3->client_random[32 - i], i);
        if (s->s3 != 0) {
            ssl3_free(s);
        }
        if (!func_L00_00516FC0(s->init_buf, 0x800)) {
            if (cb) {
                cb(s, 0x4004, 0, arg);
            }
            ERR_put_error(0x14, 0x77, 0x807, 0, 0);
            goto err;
        }
        s->state = 0x1020;
        s->s2->ssl2_rollback = 1;
        if (!ssl2_setup_buffers(s)) {
            goto err;
        }
        if (!ssl2_grow_read_buffer(s, read_count + 0x12C)) {
            goto err;
        }
        s->rstate = 0xF0;
        s->packet_length = read_count;
        s->packet = s->s2->rbuf;
        libc_memcpy(s->packet, buf, read_count);
        s->s2->rbuf_left = read_count;
        s->s2->rbuf_offs = 0;
        s->s2->write_sequence = 1;
        s->method = func_L00_004FBD90();
        s->handshake_func = SSL_connect;
    } else if (packet[0] == 0x16 && packet[1] == 3 && (packet[2] == 0 || packet[2] == 1) && packet[5] == 2) {
        if (!ssl_init_buffering(s, 1)) {
            goto err;
        }
        s->state = 0x1120;
        s->rstate = 0xF0;
        s->packet_length = read_count;
        s->packet = s->s3->rbuf_buf;
        libc_memcpy(s->packet, buf, read_count);
        s->s3->rbuf_left = read_count;
        s->s3->rbuf_offset = 0;
        if (packet[2] == 0 && !(s->options & 0x2000000)) {
            s->version = 0x300;
            s->method = func_L00_00502050();
        } else if (packet[2] == 1 && !(s->options & 0x4000000)) {
            s->version = 0x301;
            s->method = func_L00_005083B8();
        } else {
            if (cb) {
                cb(s, 0x4004, 0, arg);
            }
            ERR_put_error(0x14, 0x77, 0x102, 0, 0);
            goto err;
        }
        s->handshake_func = SSL_connect;
    } else if (packet[0] == 0x15 && packet[1] == 3 && (packet[2] == 0 || packet[2] == 1) && packet[3] == 0 && packet[4] == 2) {
        void (*info)(void *, s32, s32) = 0;
        s32 j;

        if (s->info_callback != 0) {
            info = s->info_callback;
        } else {
            info = s->ctx->info_callback;
        }
        i = packet[5];
        if (info != 0) {
            j = (i << 8) | packet[6];
            info(s, 0x4004, j);
        }
        if (cb) {
            cb(s, 0x4004, (i << 8) | packet[6], arg);
        }
        s->rwstate = 1;
        ERR_put_error(0x14, 0x77, 1000 + packet[6], 0, 0);
        goto err;
    } else {
        ERR_put_error(0x14, 0x77, 0xFC, 0, 0);
        goto err;
    }
    s->init_num = 0;
    if (!ssl_get_new_session(s, 0)) {
        goto err;
    }
    s->first_packet = 1;
    return SSL_connect(s);
err:
    return -1;
}
