/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004EAED8). */
/* log: v1 ssl3_send_finished shape */
typedef struct {
    u8 _p0[0x14];
    s32 (*final_finish_mac)(void *, s32, s32, s32, s32, u8 *);
} Type2;

typedef struct {
    u8 _p0[0x54];
    Type2 *ssl3_enc;
} Type3;

typedef struct {
    u8 _p0[0xF8];
    s32 finish_dgst1;
    s32 finish_dgst2;
} Type4;

typedef struct {
    s32 length;
    u8 *data;
} Type5;

typedef struct {
    u8 _p0[8];
    Type3 *method;
    u8 _pC[0x30 - 0xC];
    s32 state;
    u8 _p34[0x3C - 0x34];
    Type5 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 _p48[0x54 - 0x48];
    Type4 *s3;
} Type6;

extern s32 func_L00_00505F80(void *, s32);

s32 func_L00_00526CD8(Type6 *s, s32 a, s32 b, s32 sender, s32 slen) {
    u8 *p, *d;
    s32 i;
    unsigned long l;

    if (s->state == a) {
        d = s->init_buf->data;
        p = &d[4];

        i = s->method->ssl3_enc->final_finish_mac(s, s->s3->finish_dgst1, s->s3->finish_dgst2, sender, slen, p);
        if (i == 0) {
            return -1;
        }
        l = i;
        *(d++) = 0x14;
        d[0] = (u8)((l >> 16) & 0xff);
        d[1] = (u8)((l >> 8) & 0xff);
        d[2] = (u8)(l & 0xff);
        s->init_num = (s32)l + 4;
        s->init_off = 0;
        s->state = b;
    }
    return func_L00_00505F80(s, 0x16);
}
