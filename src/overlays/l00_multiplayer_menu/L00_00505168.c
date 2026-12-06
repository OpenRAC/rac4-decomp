/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C9368). */
typedef struct Type2 Type2;
typedef struct Type3 {
    u8 pad0[0xA4];
    s32 xA4;
    s32 xA8;
    s32 xAC;
    u8 padB0[0x38];
    s32 xE8;
    s32 xEC;
    s32 xF0;
    s32 xF4;
} Type3;
typedef struct Type4 {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[4];
    s32 x18;
    u8 pad1C[0x38];
    Type3 *p54;
} Type4;

struct Type5;
struct Type6;

typedef struct Type7 {
    s32 (*enc)(struct Type5 *, s32);
    s32 (*mac)(struct Type5 *, u8 *, s32);
} Type7;

typedef struct Type8 {
    char _p0[0x54];
    Type7 *enc;
} Type8;

typedef struct Type5 {
    s32 version;
    s32 f4;
    Type8 *method;
    char _pC[0x54 - 0xC];
    struct Type6 *s3;
    char _p58[0x74 - 0x58];
    s32 mac_size;
    void *write_hash;
    void *enc_write_ctx;
    char _p80[0xB0 - 0x80];
    void *session;
} Type5;

typedef struct Type9 {
    char _p0[8];
    s32 left;
    s32 offset;
    u8 *buf;
} Type9;

typedef struct Type10 {
    s32 type;
    u32 length;
    s32 f8;
    u8 *data;
    u8 *input;
} Type10;

typedef struct Type6 {
    char _p0[0x9C];
    Type9 wbuf;
    char _pB0[0xCC - 0xB0];
    Type10 wrec;
    char _pE0[0xE8 - 0xE0];
    u32 wpend_tot;
    s32 wpend_type;
    s32 wpend_ret;
    u8 *wpend_buf;
    char _pF8[0x10C - 0xF8];
    s32 alert_dispatch;
} Type6;

struct Type4;
extern s32 func_L00_00505368(struct Type4 *, s32, s32, s32);
extern s32 func_L00_00505E00(void *);
extern void *func_0011A370(void *, const void *, unsigned int);

s32 func_L00_00505168(Type2 *arg0, s32 type, s32 arg2, s32 len) {
    Type5 *s = (Type5 *)arg0;
    u8 *buf = (u8 *)arg2;
    u8 *p;
    u8 *plen;
    s32 i;
    s32 mac_size;
    s32 clear = 0;
    Type10 *wr;
    Type9 *wb;
    void *sess;

    if (s->s3->wbuf.left != 0) {
        return func_L00_00505368((struct Type4 *)s, type, (s32)buf, len);
    }
    if (s->s3->alert_dispatch) {
        i = func_L00_00505E00(s);
        if (i <= 0) {
            return i;
        }
    }
    if (len == 0) {
        return len;
    }
    wr = &s->s3->wrec;
    wb = &s->s3->wbuf;
    sess = s->session;
    if (sess == 0 || s->enc_write_ctx == 0 || s->write_hash == 0) {
        clear = 1;
    }
    if (clear) {
        mac_size = 0;
    } else {
        mac_size = s->mac_size;
    }
    p = wb->buf;
    *(p++) = type & 0xFF;
    wr->type = type;
    *(p++) = s->version >> 8;
    *(p++) = s->version & 0xFF;
    plen = p;
    p += 2;
    wr->data = p;
    wr->length = len;
    wr->input = buf;
    func_0011A370(wr->data, wr->input, wr->length);
    wr->input = wr->data;
    if (mac_size != 0) {
        if (s->method->enc->mac(s, &p[wr->length], 1) <= 0) {
            goto err;
        }
        wr->length += mac_size;
        wr->input = p;
        wr->data = p;
    }
    s->method->enc->enc(s, 1);
    plen[0] = wr->length >> 8;
    plen[1] = wr->length & 0xFF;
    wr->type = type;
    wr->length += 5;
    wb->left = wr->length;
    wb->offset = 0;
    s->s3->wpend_tot = len;
    s->s3->wpend_buf = buf;
    s->s3->wpend_type = type;
    s->s3->wpend_ret = len;
    return func_L00_00505368((struct Type4 *)s, type, (s32)buf, len);
err:
    return -1;
}
