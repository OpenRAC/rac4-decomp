/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C57B0). */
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
} Type3;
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
    Type3 *ctx;              /* 0xDC */
    u8 padE0[0x28];
    s32 first_packet;               /* 0x108 */
    u8 pad10C[0x8];
    s32 max_len;                    /* 0x114 */
} SslConnection;

typedef struct {
    u8 pad0[0x28];
    s32 left;
    s32 offset;
    u8 *buf;
} Type5;

typedef struct {
    u8 pad0[0xC];
    void *rbio;
    u8 pad10[0x8];
    s32 rwstate;
    u8 pad1C[0x2C];
    u8 *packet;
    s32 packet_length;
    Type5 *s3;
    u8 pad54[0x4];
    s32 read_ahead;
    u8 pad5C[0xB8];
    u32 limit;
} Type6;

extern void *libc_memcpy(void *, const void *, unsigned int);
extern s32 *libc_errno_ptr(void);
extern s32 bio_read(void *, char *, s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Makes n bytes of the SSLv2 packet available in the read buffer, reading from the BIO as
   needed; with extend set they are added to the current packet. Returns n or the I/O result. */
s32 ssl2_read_n(SslConnection *ssl, s32 n, u32 max, s32 extend) {
    s32 i, off, left;
    Type5 *s2;

    left = ((Type6 *)ssl)->s3->left;
    if (left >= n) {
        if (extend) {
            ((Type6 *)ssl)->packet_length += n;
        } else {
            ((Type6 *)ssl)->packet = ((Type6 *)ssl)->s3->buf + ((Type6 *)ssl)->s3->offset;
            ((Type6 *)ssl)->packet_length = n;
        }
        ((Type6 *)ssl)->s3->left -= n;
        ((Type6 *)ssl)->s3->offset += n;
        return n;
    }
    off = 0;
    if (!((Type6 *)ssl)->read_ahead)
        max = n;
    if (((Type6 *)ssl)->limit < max)
        max = ((Type6 *)ssl)->limit;
    if (left != 0 || (((Type6 *)ssl)->packet_length != 0 && extend)) {
        i = left;
        if (extend) {
            off = ((Type6 *)ssl)->packet_length;
            if (((Type6 *)ssl)->packet != ((Type6 *)ssl)->s3->buf)
                libc_memcpy(((Type6 *)ssl)->s3->buf, ((Type6 *)ssl)->packet, i + off);
        } else {
            if (((Type6 *)ssl)->s3->offset != 0) {
                libc_memcpy(((Type6 *)ssl)->s3->buf, ((Type6 *)ssl)->s3->buf + ((Type6 *)ssl)->s3->offset, i);
                ((Type6 *)ssl)->s3->offset = 0;
            }
        }
        ((Type6 *)ssl)->s3->left = 0;
    } else {
        i = 0;
    }
    ((Type6 *)ssl)->packet = ((Type6 *)ssl)->s3->buf;
    while (i < n) {
        s32 r;
        *libc_errno_ptr() = 0;
        if (((Type6 *)ssl)->rbio != 0) {
            ((Type6 *)ssl)->rwstate = 3;
            r = bio_read(((Type6 *)ssl)->rbio, (char *)((Type6 *)ssl)->s3->buf + (off + i), max - i);
        } else {
            ERR_put_error(0x14, 0x70, 0xD3, 0, 0);
            r = -1;
        }
        if (r <= 0) {
            ((Type6 *)ssl)->s3->left += i;
            return r;
        }
        i += r;
    }
    s2 = ((Type6 *)ssl)->s3;
    if (n < i) {
        s2->offset = n + off;
        ((Type6 *)ssl)->s3->left = i - n;
    } else {
        s2->offset = 0;
        ((Type6 *)ssl)->s3->left = 0;
    }
    if (extend) {
        ((Type6 *)ssl)->packet_length += n;
    } else {
        ((Type6 *)ssl)->packet_length = n;
    }
    ((Type6 *)ssl)->rwstate = 1;
    return n;
}
