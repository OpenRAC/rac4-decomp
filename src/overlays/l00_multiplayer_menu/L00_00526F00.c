/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004EB100). */
/* log: v1 ssl3_output_cert_chain shape */
typedef struct {
    s32 num;
    void **data;
} Type2;

typedef struct {
    s32 length;
    u8 *data;
} Type3;

typedef struct {
    u8 _p0[0x18];
    void *cert_store;
    u8 _p1C[0x110 - 0x1C];
    Type2 *extra_certs;
} Type4;

typedef struct {
    u8 _p0[0x3C];
    Type3 *init_buf;
    u8 _p40[0x88 - 0x40];
    Type2 *chain;
    u8 _p8C[0xDC - 0x8C];
    Type4 *ctx;
} Type5;

typedef struct {
    s32 type;
    void *x509;
} Type6;

extern s32 func_L00_00516FC0(void *, s32);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void *func_L00_004F7F98(void);
extern s32 func_L00_004F7FE0(void *, void *, void *, void *);
extern void *func_L00_004F7B50(void *);
extern s32 func_L00_004F7F50(void *, s32, void *, Type6 *);
extern void func_L00_004F79A0(void *);
extern s32 func_L00_004F7A30(void *, u8 **);
extern void *func_L00_004F7B98(void *);
extern s32 func_L00_004F7C70(void *, void *);
extern void func_L00_004F8070(void *);
extern void func_L00_004F8028(void *);

unsigned long func_L00_00526F00(Type5 *s, void *x) {
    u8 *p;
    s32 n, i;
    unsigned long l = 7;
    Type3 *buf;
    void *xs_ctx = 0;
    Type6 obj;

    buf = s->init_buf;
    if (!func_L00_00516FC0(buf, 0x800)) {
        func_L00_004F84C8(20, 148, 0x807, 0, 0);
        return 0;
    }
    if (x != 0) {
        if (s->ctx->cert_store != 0) {
            xs_ctx = func_L00_004F7F98();
            if (xs_ctx == 0) {
                return 0;
            }
            func_L00_004F7FE0(xs_ctx, s->ctx->cert_store, 0, 0);
        }
        for (;;) {
            n = func_L00_004F7A30(x, 0);
            if (!func_L00_00516FC0(buf, (s32)(n + l + 3))) {
                func_L00_004F84C8(20, 148, 0x807, 0, 0);
                return 0;
            }
            p = &buf->data[l];
            p[0] = (u8)((n >> 16) & 0xff), p[1] = (u8)((n >> 8) & 0xff), p[2] = (u8)(n & 0xff), p += 3;
            func_L00_004F7A30(x, &p);
            l += n + 3;
            if (func_L00_004F7C70(func_L00_004F7B98(x), func_L00_004F7B50(x)) == 0) {
                break;
            }
            if (s->ctx->cert_store == 0 || s->chain != 0) {
                break;
            }
            i = func_L00_004F7F50(xs_ctx, 1, func_L00_004F7B50(x), &obj);
            if (i <= 0) {
                break;
            }
            x = obj.x509;
            func_L00_004F79A0(x);
        }
        if (s->ctx->cert_store != 0) {
            func_L00_004F8070(xs_ctx);
            func_L00_004F8028(xs_ctx);
        }
    }

    if (s->chain != 0) {
        for (i = 0; i < s->chain->num; i++) {
            x = s->chain->data[i];
            n = func_L00_004F7A30(x, 0);
            if (!func_L00_00516FC0(buf, (s32)(n + l + 3))) {
                func_L00_004F84C8(20, 148, 0x807, 0, 0);
                return 0;
            }
            p = &buf->data[l];
            p[0] = (u8)((n >> 16) & 0xff), p[1] = (u8)((n >> 8) & 0xff), p[2] = (u8)(n & 0xff), p += 3;
            func_L00_004F7A30(x, &p);
            l += n + 3;
        }
    }

    if (s->ctx->extra_certs != 0) {
        for (i = 0; i < s->ctx->extra_certs->num; i++) {
            x = s->ctx->extra_certs->data[i];
            n = func_L00_004F7A30(x, 0);
            if (!func_L00_00516FC0(buf, (s32)(n + l + 3))) {
                func_L00_004F84C8(20, 148, 0x807, 0, 0);
                return 0;
            }
            p = &buf->data[l];
            p[0] = (u8)((n >> 16) & 0xff), p[1] = (u8)((n >> 8) & 0xff), p[2] = (u8)(n & 0xff), p += 3;
            func_L00_004F7A30(x, &p);
            l += n + 3;
        }
    }

    l -= 7;
    p = &buf->data[4];
    p[0] = (u8)((l >> 16) & 0xff), p[1] = (u8)((l >> 8) & 0xff), p[2] = (u8)(l & 0xff), p += 3;
    l += 3;
    p = &buf->data[0];
    *(p++) = 0xB;
    p[0] = (u8)((l >> 16) & 0xff), p[1] = (u8)((l >> 8) & 0xff), p[2] = (u8)(l & 0xff), p += 3;
    l += 4;
    return l;
}
