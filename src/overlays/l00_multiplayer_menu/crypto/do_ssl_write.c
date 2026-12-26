/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C5C88). */
typedef struct Type2 Type2;
typedef struct Ssl2WriteState {
    u8 pad0[0x14];
    s32 wpend_tot;
    s32 wpend_buf;
    s32 wpend_off;
    s32 wpend_len;
    s32 wpend_ret;
    u8 pad28[0x10];
    s32 write_ptr;
} Ssl2WriteState;
typedef struct SslWriteView {
    u8 pad0[0x10];
    s32 write_bio;
    u8 pad14[4];
    s32 rwstate;
    u8 pad1C[0x34];
    Ssl2WriteState *s2;
} SslWriteView;

typedef struct Ssl2State {
    /* 0x00 */ s32 three_byte_header;
    /* 0x04 */ s32 clear_text;
    /* 0x08 */ s32 escape;
    /* 0x0C */ u8 pad0C[0x8];
    /* 0x14 */ u32 wpend_tot;
    /* 0x18 */ const u8 *wpend_buf;
    /* 0x1C */ s32 wpend_off;
    /* 0x20 */ s32 wpend_len;
    /* 0x24 */ s32 wpend_ret;
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u8 *wbuf;
    /* 0x38 */ u8 *write_ptr;
    /* 0x3C */ u8 pad3C[0x4];
    /* 0x40 */ u32 padding;
    /* 0x44 */ u8 pad44[0x8];
    /* 0x4C */ u32 wlength;
    /* 0x50 */ u32 wact_data_length;
    /* 0x54 */ u8 pad54[0x4];
    /* 0x58 */ u8 *wact_data;
    /* 0x5C */ u8 *mac_data;
    /* 0x60 */ u8 pad60[0x80];
    /* 0xE0 */ unsigned long write_sequence;
} Ssl2State;

typedef struct SslConnection {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ Ssl2State *s2;
    /* 0x54 */ u8 pad54[0x1C];
    /* 0x70 */ void *enc_ctx;
    /* 0x74 */ u32 mac_size;
    /* 0x78 */ u8 pad78[0x98];
    /* 0x110 */ u32 max_record;
} SslConnection;

extern void *libc_memcpy(void *, const void *, u32);
extern u32 evp_cipher_ctx_block_size(void *);
extern void ssl2_mac(SslConnection *, u8 *, s32);
extern void ssl2_enc(SslConnection *, s32);

/* OpenSSL's do_ssl_write (s2_pkt.c) */
s32 do_ssl_write(Type2 *ssl, s32 data, s32 data_len) {
    SslConnection *s = (SslConnection *)ssl;
    const u8 *buf = (const u8 *)data;
    u32 len = data_len;
    u32 body_len, rounded_len, original_len, padding_len, mac_size, block_size, header_len;
    u8 *header;

    original_len = len;
    if (s->s2->wpend_len != 0) {
        return ssl2_write_pending((SslWriteView *)s, (s32)buf, len);
    }
    if (s->s2->clear_text) {
        mac_size = 0;
    } else {
        mac_size = s->mac_size;
    }
    if (s->s2->clear_text) {
        if (len > s->max_record - 2) {
            len = s->max_record - 2;
        }
        padding_len = 0;
        s->s2->three_byte_header = 0;
    } else {
        block_size = evp_cipher_ctx_block_size(s->enc_ctx);
        body_len = len + mac_size;
        if (body_len > s->max_record - 3 && !s->s2->escape) {
            if (body_len > s->max_record - 2) {
                body_len = s->max_record - 2;
            }
            rounded_len = body_len - (body_len % block_size);
            len = rounded_len - mac_size;
            s->s2->three_byte_header = 0;
            padding_len = 0;
        } else if (block_size <= 1 && !s->s2->escape) {
            s->s2->three_byte_header = 0;
            padding_len = 0;
        } else {
            padding_len = body_len % block_size;
            padding_len = (padding_len == 0) ? 0 : (block_size - padding_len);
            if (s->s2->escape) {
                s->s2->three_byte_header = 1;
                if (body_len > s->max_record - 3) {
                    body_len = s->max_record - 3;
                }
            } else {
                s->s2->three_byte_header = (padding_len == 0) ? 0 : 1;
            }
        }
    }
    header_len = (s->s2->three_byte_header == 1) ? 3 : 2;
    s->s2->wlength = len;
    s->s2->padding = padding_len;
    s->s2->mac_data = &s->s2->wbuf[header_len];
    s->s2->wact_data = &s->s2->wbuf[header_len + mac_size];
    libc_memcpy(s->s2->wact_data, buf, len);
    if (!s->s2->clear_text) {
        s->s2->wact_data_length = len + padding_len;
        ssl2_mac(s, s->s2->mac_data, 1);
        s->s2->wlength += padding_len + mac_size;
        ssl2_enc(s, 1);
    }
    s->s2->wpend_len = s->s2->wlength;
    if (s->s2->three_byte_header) {
        header = s->s2->mac_data;
        header -= 3;
        header[0] = (s->s2->wlength >> 8) & 0x3F;
        if (s->s2->escape) {
            header[0] |= 0x40;
        }
        header[1] = s->s2->wlength & 0xFF;
        header[2] = s->s2->padding;
        s->s2->wpend_len += 3;
    } else {
        header = s->s2->mac_data;
        header -= 2;
        header[0] = ((s->s2->wlength >> 8) & 0x7F) | 0x80;
        header[1] = s->s2->wlength & 0xFF;
        s->s2->wpend_len += 2;
    }
    s->s2->write_ptr = header;
    s->s2->write_sequence = (s->s2->write_sequence + 1) & 0xFFFFFFFF;
    s->s2->wpend_tot = original_len;
    s->s2->wpend_buf = buf;
    s->s2->wpend_ret = len;
    s->s2->wpend_off = 0;
    return ssl2_write_pending((SslWriteView *)s, (s32)buf, original_len);
}
