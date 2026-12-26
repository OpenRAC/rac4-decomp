/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C52B0). */
typedef struct {
    s32 three_byte_header;  /* 0x00 */
    s32 clear_text;         /* 0x04 */
    s32 escape;             /* 0x08 */
    u8 pad0C[0x24];
    u8 *rbuf;               /* 0x30 */
    u8 pad34[0xC];
    s32 padding;            /* 0x40 */
    u32 rlength;            /* 0x44 */
    s32 ract_data_length;   /* 0x48 */
    u8 pad4C[0x8];
    u8 *ract_data;          /* 0x54 */
    u8 pad58[0x4];
    u8 *mac_data;           /* 0x5C */
    u8 *pad_data;           /* 0x60 */
    u8 pad64[0x74];
    u64 read_sequence;      /* 0xD8 */
} Ssl2State;

typedef struct {
    u8 pad0[0x88];
    void (*cb)(void *, s32, void *);  /* 0x88 */
    void *cb_arg;                     /* 0x8C */
} SslContext;

typedef struct SslConnection {
    u8 pad0[0x18];
    s32 rwstate;                    /* 0x18 */
    s32 in_handshake;               /* 0x1C */
    s32 (*handshake_func)(struct SslConnection *); /* 0x20 */
    u8 pad24[0x14];
    s32 rstate;                     /* 0x38 */
    u8 pad3C[0xC];
    u8 *packet;                     /* 0x48 */
    s32 packet_length;              /* 0x4C */
    Ssl2State *s2;                /* 0x50 */
    u8 pad54[0x14];
    s32 mac_size;                   /* 0x68 */
    u8 pad6C[0x4];
    void *read_ctx;                 /* 0x70 */
    u8 pad74[0x58];
    void (*msg_cb)(struct SslConnection *, s32, void *); /* 0xCC */
    void *msg_cb_arg;               /* 0xD0 */
    u8 padD4[0x8];
    SslContext *ctx;              /* 0xDC */
    u8 padE0[0x28];
    s32 first_packet;               /* 0x108 */
    u8 pad10C[0x8];
    s32 max_len;                    /* 0x114 */
} SslConnection;

extern s32 ssl2_setup_buffers(SslConnection *);
extern s32 SSL_state(SslConnection *);
extern int ssl2_grow_read_buffer(void *, int);
extern s32 ssl2_read_n(SslConnection *, s32, u32, s32);
extern void ssl2_enc(SslConnection *, s32);
extern void ssl2_mac(SslConnection *, u8 *, s32);
extern u32 evp_cipher_ctx_block_size(void *);
extern s32 libc_memcmp(void *, void *, s32);
extern s32 *libc_errno_ptr(void);
extern void *libc_memcpy(void *, const void *, unsigned int);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl2_read(SslConnection *, u8 *, s32);

/* Returns up to len bytes of application data, reading, decrypting and checking the MAC of the
   next SSLv2 record when none is buffered. */
s32 ssl2_read(SslConnection *ssl, u8 *buf, s32 len) {
    s32 ret, i;
    u32 mac_size = 0;
    u8 *p;
    u8 mac[32];
    void (*cb)(SslConnection *, s32, void *) = 0;
    void *cb_arg = 0;

    if (ssl->s2->rbuf == 0) {
        if (!ssl2_setup_buffers(ssl))
            return -1;
    }
    if (SSL_state(ssl) & 0x3000) {
        if (!ssl->in_handshake) {
            if (ssl->handshake_func == 0) {
                ERR_put_error(0x14, 0x7D, 0x44D, 0, 0);
                return -1;
            }
            ret = ssl->handshake_func(ssl);
            if (ret < 0)
                return ret;
            if (ret == 0) {
                ERR_put_error(0x14, 0x7D, 0xE5, 0, 0);
                return -1;
            }
        }
    }
    *libc_errno_ptr() = 0;
    ssl->rwstate = 1;
    if (len <= 0)
        return len;

    if (ssl->s2->ract_data_length != 0) {
        if (len > ssl->s2->ract_data_length)
            ret = ssl->s2->ract_data_length;
        else
            ret = len;
        libc_memcpy(buf, ssl->s2->ract_data, ret);
        ssl->s2->ract_data_length -= ret;
        ssl->s2->ract_data += ret;
        if (ssl->s2->ract_data_length == 0)
            ssl->rstate = 0xF0;
        return ret;
    }

    if (ssl->rstate == 0xF0) {
        if (ssl->first_packet) {
            if (ssl->s2->rbuf == 0) {
                if (!ssl2_grow_read_buffer(ssl, ssl->max_len))
                    return -1;
            }
            ret = ssl2_read_n(ssl, 5, ssl->max_len, 0);
            if (ret <= 0)
                return ret;
            p = ssl->packet;
            ssl->first_packet = 0;
            if (!((p[0] & 0x80) && (p[2] == 1 || p[2] == 4))) {
                ERR_put_error(0x14, 0x7D, 0xAF, 0, 0);
                return -1;
            }
        } else {
            ret = ssl2_read_n(ssl, 2, ssl->max_len, 0);
            if (ret <= 0)
                return ret;
        }
        ssl->rstate = 0xF1;
        p = ssl->packet;
        ssl->s2->escape = 0;
        ssl->s2->rlength = (p[0] << 8) | p[1];
        if (p[0] & 0x80) {
            ssl->s2->three_byte_header = 0;
            ssl->s2->rlength &= 0x7FFF;
        } else {
            ssl->s2->three_byte_header = 1;
            ssl->s2->rlength &= 0x3FFF;
            ssl->s2->escape = (p[0] & 0x40) ? 1 : 0;
        }
    }

    if (ssl->rstate == 0xF1) {
        ret = ssl->s2->rlength + 2 + ssl->s2->three_byte_header;
        if (ret > ssl->max_len) {
            if (!ssl2_grow_read_buffer(ssl, ret))
                return -1;
        }
        if (ret > ssl->packet_length) {
            ret -= ssl->packet_length;
            i = ssl2_read_n(ssl, ret, ret, 1);
            if (i <= 0)
                return i;
        }
        ssl->rstate = 0xF0;
        p = ssl->packet + 2;
        if (ssl->s2->three_byte_header) {
            ssl->s2->padding = *(p++);
        } else {
            ssl->s2->padding = 0;
        }
        if (ssl->s2->clear_text) {
            ssl->s2->mac_data = p;
            ssl->s2->ract_data = p;
            ssl->s2->pad_data = 0;
        } else {
            mac_size = ssl->mac_size;
            ssl->s2->mac_data = p;
            ssl->s2->ract_data = p + mac_size;
            ssl->s2->pad_data = &p[mac_size + ssl->s2->rlength - ssl->s2->padding];
        }
        ssl->s2->ract_data_length = ssl->s2->rlength;
        if (!ssl->s2->clear_text && ssl->s2->rlength >= mac_size) {
            ssl2_enc(ssl, 0);
            ssl->s2->ract_data_length -= mac_size;
            ssl2_mac(ssl, mac, 0);
            ssl->s2->ract_data_length -= ssl->s2->padding;
            if (libc_memcmp(mac, ssl->s2->mac_data, mac_size) != 0
                || ssl->s2->rlength % evp_cipher_ctx_block_size(ssl->read_ctx) != 0) {
                ERR_put_error(0x14, 0x7D, 0x71, 0, 0);
                return -1;
            }
        }
        ssl->s2->read_sequence = (ssl->s2->read_sequence + 1) & 0xFFFFFFFF;
        if (ssl->s2->ract_data_length == 0)
            return 0;
        ret = ssl2_read(ssl, buf, len);
        if (!ssl->in_handshake) {
            if (ssl->msg_cb != 0) {
                cb = ssl->msg_cb;
                cb_arg = ssl->msg_cb_arg;
            } else if (ssl->ctx->cb != 0) {
                cb = ssl->ctx->cb;
                cb_arg = ssl->ctx->cb_arg;
            }
            if (cb != 0)
                cb(ssl, 4, cb_arg);
        }
        return ret;
    }
    ERR_put_error(0x14, 0x7D, 0x7E, 0, 0);
    return -1;
}
