/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C8C10). */
typedef struct Type2 {
    char pad[0x8C];
    s32 left;
    s32 offset;
    u8 *buf;
    s32 len;
} Type2;
typedef struct Type3 {
    char pad0[0xC];
    void *rbio;
    char pad10[8];
    s32 rwstate;
    char pad1C[0x2C];
    u8 *packet;
    u32 packet_length;
    char pad50[4];
    Type2 *s3;
    s32 read_ahead;
} Type3;
extern void *func_0011A370(void *, const void *, unsigned int);
extern s32 *func_0011A1A0(void);
extern s32 func_L00_00516990(void *, u8 *, s32);

s32 func_L00_00504A10(Type3 *s, s32 n, s32 max, s32 extend) {
    s32 i, off, newb;

    if (s->s3->left >= n) {
        if (extend) {
            s->packet_length += n;
        } else {
            s->packet = &s->s3->buf[s->s3->offset];
            s->packet_length = n;
        }
        s->s3->left -= n;
        s->s3->offset += n;
        return n;
    }

    if (!s->read_ahead) max = n;
    if (max > s->s3->len) max = s->s3->len;

    off = 0;
    if (s->s3->left != 0 || (s->packet_length != 0 && extend)) {
        newb = s->s3->left;
        if (extend) {
            off = s->packet_length;
            if (s->packet != s->s3->buf)
                func_0011A370(s->s3->buf, s->packet, newb + off);
        } else if (s->s3->offset != 0) {
            func_0011A370(s->s3->buf, &s->s3->buf[s->s3->offset], newb);
            s->s3->offset = 0;
        }
        s->s3->left = 0;
    } else {
        newb = 0;
    }

    s->packet = s->s3->buf;

    while (newb < n) {
        *func_0011A1A0() = 0;
        if (s->rbio != 0) {
            s->rwstate = 3;
            i = func_L00_00516990(s->rbio, &s->s3->buf[off + newb], max - newb);
        } else {
            func_L00_004F84C8(0x14, 0x96, 0xD3, 0, 0);
            i = -1;
        }
        if (i <= 0) {
            s->s3->left += newb;
            return i;
        }
        newb += i;
    }

    if (newb > n) {
        s->s3->offset = n + off;
        s->s3->left = newb - n;
    } else {
        s->s3->offset = 0;
        s->s3->left = 0;
    }

    if (extend)
        s->packet_length += n;
    else
        s->packet_length += n;
    s->rwstate = 1;
    return n;
}
