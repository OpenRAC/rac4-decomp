/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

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
} Type2;

typedef struct {
    u8 pad0[0x88];
    void (*cb)(void *, s32, void *);  /* 0x88 */
    void *cb_arg;                     /* 0x8C */
} Type3;

typedef struct Type4 {
    u8 pad0[0x18];
    s32 rwstate;                    /* 0x18 */
    s32 in_handshake;               /* 0x1C */
    s32 (*handshake_func)(struct Type4 *); /* 0x20 */
    u8 pad24[0x14];
    s32 rstate;                     /* 0x38 */
    u8 pad3C[0xC];
    u8 *packet;                     /* 0x48 */
    s32 packet_length;              /* 0x4C */
    Type2 *s2;                /* 0x50 */
    u8 pad54[0x14];
    s32 mac_size;                   /* 0x68 */
    u8 pad6C[0x4];
    void *read_ctx;                 /* 0x70 */
    u8 pad74[0x58];
    void (*msg_cb)(struct Type4 *, s32, void *); /* 0xCC */
    void *msg_cb_arg;               /* 0xD0 */
    u8 padD4[0x8];
    Type3 *ctx;              /* 0xDC */
    u8 padE0[0x28];
    s32 first_packet;               /* 0x108 */
    u8 pad10C[0x8];
    s32 max_len;                    /* 0x114 */
} Type4;

extern s32 func_L00_004FDE68(Type4 *);
extern s32 func_L00_00500CE0(Type4 *);
extern int func_L00_004FDF18(void *, int);
extern s32 func_L00_005015B0(Type4 *, s32, u32, s32);
extern void func_L00_00526B18(Type4 *, s32);
extern void func_L00_00526BC0(Type4 *, u8 *, s32);
extern u32 func_L00_0051A708(void *);
extern s32 func_0011A2DC(void *, void *, s32);
extern s32 *func_0011A1A0(void);
extern void *func_0011A370(void *, const void *, unsigned int);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_005010B0(Type4 *, u8 *, s32);

s32 func_L00_005010B0(Type4 *s, u8 *buf, s32 len) {
    s32 n, i;
    u32 mac_size = 0;
    u8 *p;
    u8 mac[32];
    void (*cb)(Type4 *, s32, void *) = 0;
    void *cb_arg = 0;

    if (s->s2->rbuf == 0) {
        if (!func_L00_004FDE68(s))
            return -1;
    }
    if (func_L00_00500CE0(s) & 0x3000) {
        if (!s->in_handshake) {
            if (s->handshake_func == 0) {
                func_L00_004F84C8(0x14, 0x7D, 0x44D, 0, 0);
                return -1;
            }
            n = s->handshake_func(s);
            if (n < 0)
                return n;
            if (n == 0) {
                func_L00_004F84C8(0x14, 0x7D, 0xE5, 0, 0);
                return -1;
            }
        }
    }
    *func_0011A1A0() = 0;
    s->rwstate = 1;
    if (len <= 0)
        return len;

    if (s->s2->ract_data_length != 0) {
        if (len > s->s2->ract_data_length)
            n = s->s2->ract_data_length;
        else
            n = len;
        func_0011A370(buf, s->s2->ract_data, n);
        s->s2->ract_data_length -= n;
        s->s2->ract_data += n;
        if (s->s2->ract_data_length == 0)
            s->rstate = 0xF0;
        return n;
    }

    if (s->rstate == 0xF0) {
        if (s->first_packet) {
            if (s->s2->rbuf == 0) {
                if (!func_L00_004FDF18(s, s->max_len))
                    return -1;
            }
            n = func_L00_005015B0(s, 5, s->max_len, 0);
            if (n <= 0)
                return n;
            p = s->packet;
            s->first_packet = 0;
            if (!((p[0] & 0x80) && (p[2] == 1 || p[2] == 4))) {
                func_L00_004F84C8(0x14, 0x7D, 0xAF, 0, 0);
                return -1;
            }
        } else {
            n = func_L00_005015B0(s, 2, s->max_len, 0);
            if (n <= 0)
                return n;
        }
        s->rstate = 0xF1;
        p = s->packet;
        s->s2->escape = 0;
        s->s2->rlength = (p[0] << 8) | p[1];
        if (p[0] & 0x80) {
            s->s2->three_byte_header = 0;
            s->s2->rlength &= 0x7FFF;
        } else {
            s->s2->three_byte_header = 1;
            s->s2->rlength &= 0x3FFF;
            s->s2->escape = (p[0] & 0x40) ? 1 : 0;
        }
    }

    if (s->rstate == 0xF1) {
        n = s->s2->rlength + 2 + s->s2->three_byte_header;
        if (n > s->max_len) {
            if (!func_L00_004FDF18(s, n))
                return -1;
        }
        if (n > s->packet_length) {
            n -= s->packet_length;
            i = func_L00_005015B0(s, n, n, 1);
            if (i <= 0)
                return i;
        }
        s->rstate = 0xF0;
        p = s->packet + 2;
        if (s->s2->three_byte_header) {
            s->s2->padding = *(p++);
        } else {
            s->s2->padding = 0;
        }
        if (s->s2->clear_text) {
            s->s2->mac_data = p;
            s->s2->ract_data = p;
            s->s2->pad_data = 0;
        } else {
            mac_size = s->mac_size;
            s->s2->mac_data = p;
            s->s2->ract_data = p + mac_size;
            s->s2->pad_data = &p[mac_size + s->s2->rlength - s->s2->padding];
        }
        s->s2->ract_data_length = s->s2->rlength;
        if (!s->s2->clear_text && s->s2->rlength >= mac_size) {
            func_L00_00526B18(s, 0);
            s->s2->ract_data_length -= mac_size;
            func_L00_00526BC0(s, mac, 0);
            s->s2->ract_data_length -= s->s2->padding;
            if (func_0011A2DC(mac, s->s2->mac_data, mac_size) != 0
                || s->s2->rlength % func_L00_0051A708(s->read_ctx) != 0) {
                func_L00_004F84C8(0x14, 0x7D, 0x71, 0, 0);
                return -1;
            }
        }
        s->s2->read_sequence = (s->s2->read_sequence + 1) & 0xFFFFFFFF;
        if (s->s2->ract_data_length == 0)
            return 0;
        n = func_L00_005010B0(s, buf, len);
        if (!s->in_handshake) {
            if (s->msg_cb != 0) {
                cb = s->msg_cb;
                cb_arg = s->msg_cb_arg;
            } else if (s->ctx->cb != 0) {
                cb = s->ctx->cb;
                cb_arg = s->ctx->cb_arg;
            }
            if (cb != 0)
                cb(s, 4, cb_arg);
        }
        return n;
    }
    func_L00_004F84C8(0x14, 0x7D, 0x7E, 0, 0);
    return -1;
}
