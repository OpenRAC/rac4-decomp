/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C6BA0). */
/* OpenSSL ssl3_client_hello (s3_clnt.c) */
typedef struct {
    s32 ssl_version;
    u8 pad4[0x40];
    u32 session_id_length;
    u8 session_id[0x20];
    u8 pad68[0x24];
    s32 not_resumable;
} Type2;

typedef struct {
    u8 pad0[0x64];
    u8 client_random[0x20];
} Type3;

typedef struct {
    s32 length;
    u8 *data;
} Type4;

typedef struct {
    s32 version;
    u8 pad4[0x24];
    s32 new_session;
    u8 pad2C[0x4];
    s32 state;
    u8 pad34[0x8];
    Type4 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    Type3 *s3;
    u8 pad58[0x58];
    Type2 *session;
    u8 padB4[0x58];
    s32 client_version;
} Type5;

extern void *func_0011A370(void *, const void *, unsigned int);
extern s32 func_L00_00507530(Type5 *, s32);
extern s32 func_L00_00520F08(void);
extern s32 func_L00_00521060(s32, s32, u8 *, s32);
extern s32 func_L00_00520E90(void);
extern void func_L00_00520DC8(s32, u8 *, s32);
extern void func_L00_00520F68(s32);
extern void *func_L00_004FFF68(Type5 *);
extern s32 func_L00_004FFFD0(Type5 *, void *, u8 *);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_00505F80(Type5 *, s32);

s32 func_L00_005029A0(Type5 *s) {
    u8 *buf;
    u8 *p;
    u8 *d;
    s32 i;
    unsigned long l;
    s32 t;
    Type3 *s3;

    buf = s->init_buf->data;
    if (s->state == 0x1110) {
        if (s->session == 0 || s->session->ssl_version != s->version ||
            s->session->not_resumable) {
            if (!func_L00_00507530(s, 0)) {
                goto err;
            }
        }
        d = buf + 4;
        s3 = s->s3;
        p = s3->client_random;
        t = func_L00_00520F08();
        func_L00_00521060(t, 3, p, 8);
        p[0] = p[4];
        p[1] = p[5];
        p[2] = p[6];
        p[3] = p[7];
        p += 4;
        func_L00_00520DC8(func_L00_00520E90(), p, 0x1C);
        func_L00_00520F68(t);

        p = d;
        *(p++) = s->version >> 8;
        *(p++) = s->version;
        s->client_version = s->version;

        memcpy(p, s->s3->client_random, 0x20);
        p += 0x20;

        if (s->new_session) {
            i = 0;
        } else {
            i = s->session->session_id_length;
        }
        *(p++) = i;
        if (i != 0) {
            func_0011A370(p, s->session->session_id, i);
            p += i;
        }

        i = func_L00_004FFFD0(s, func_L00_004FFF68(s), &p[2]);
        if (i == 0) {
            func_L00_004F84C8(0x14, 0x83, 0xB5, 0, 0);
            goto err;
        }
        p[0] = i >> 8;
        p[1] = i;
        p += 2;
        p += i;

        *(p++) = 1;
        *(p++) = 0;

        l = p - d;
        d = buf;
        *(d++) = 1;
        (d[0] = (u8)((l >> 16) & 0xff), d[1] = (u8)((l >> 8) & 0xff),
         d[2] = (u8)(l & 0xff)), d += 3;

        s->state = 0x1111;
        s->init_num = p - buf;
        s->init_off = 0;
    }
    return func_L00_00505F80(s, 0x16);
err:
    return -1;
}
