/* cflags: @ee29 @eeas -O2 -G8 */
/* C adapted from rac3 func_L39_004C6E08 (L39); names from relocations vs retail. */
#include "common.h"



typedef struct {
    s32 ssl_version;
    u8 pad4[0x40];
    u32 session_id_length;
    u8 session_id[0x20];
    u8 pad68[0x24];
    s32 not_resumable;
} SESS_004C6BA0;

typedef struct {
    u8 pad0[0x64];
    u8 client_random[0x20];
} S3_004C6BA0;

typedef struct {
    s32 length;
    u8 *data;
} BUF_004C6BA0;

typedef struct {
    s32 version;
    u8 pad4[0x24];
    s32 new_session;
    u8 pad2C[0x4];
    s32 state;
    u8 pad34[0x8];
    BUF_004C6BA0 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    S3_004C6BA0 *s3;
    u8 pad58[0x58];
    SESS_004C6BA0 *session;
    u8 padB4[0x58];
    s32 client_version;
} SSL_004C6BA0;

extern void *func_0011A370(void *, const void *, unsigned int);

extern s32 func_L00_00507530(SSL_004C6BA0 *, s32);

extern void func_L00_004F84C8(s32, s32, s32, s32, s32);

typedef struct { u8 b[32]; } V32_004C6E08;
typedef struct {
    char _p0[0x38];
    s32 (*f38)(void *);
    s32 (*f3C)(void *, void *);
} T8_004C6E08;
typedef struct {
    char _p0[0x44];
    s32 f44;
    u8 f48[0xAC - 0x48];
    s32 fAC;
} TB0_004C6E08;
typedef struct {
    char _p0[0x44];
    V32_004C6E08 f44;
    char _p64[0x15C - 0x64];
    s32 f15C;
} T54_004C6E08;
typedef struct { s32 f0; u8 *f4; } T3C_004C6E08;
typedef struct {
    s32 f0;
    char _p4[4];
    T8_004C6E08 *f8;
    char _pC[0x3C - 0xC];
    T3C_004C6E08 *f3C;
    char _p40[0x54 - 0x40];
    T54_004C6E08 *f54;
    char _p58[4];
    s32 f5C;
    char _p60[0xB0 - 0x60];
    s32 fB0;
    char _pB4[0x100 - 0xB4];
    s64 f100;
} S_004C6E08;
extern s32 func_L00_004FFF98(S_004C6E08 *);
extern s32 func_L00_005080C8(s32, s32);
s32 func_L00_00502C08(S_004C6E08 *a) {
    s32 out;
    long r;
    u8 *p;
    u8 *start;
    u32 len;
    u32 res;
    u32 err;

    r = func_L00_00527340(a, 0x1120, 0x1121, 2, 0x400, &out);
    if (out == 0) {
        return r;
    }
    p = a->f3C->f4;
    start = p;
    if (p[0] != (a->f0 >> 8) || p[1] != (a->f0 & 0xFF)) {
        func_L00_004F84C8(20, 0x92, 0x10A, 0, 0);
        err = 0x46;
        a->f0 = (a->f0 & 0xFF00) | p[1];
        goto fail;
    }
    p += 2;
    a->f54->f44 = *(V32_004C6E08 *)p;
    p += 0x20;
    len = *p++;
    if (len > 0x20) {
        err = 0x2F;
        func_L00_004F84C8(20, 0x92, 0x451, 0, 0);
        goto fail;
    }
    if (len != 0 && len == ((TB0_004C6E08 *)a->fB0)->f44 && func_0011A2DC(p, ((TB0_004C6E08 *)a->fB0)->f48, len) == 0) {
        a->f5C = 1;
    } else {
        a->f5C = 0;
        if (((TB0_004C6E08 *)a->fB0)->f44 != 0) {
            if (func_L00_00507530((void *)a, 0) == 0) {
                err = 0x50;
                goto fail;
            }
        }
        ((TB0_004C6E08 *)a->fB0)->f44 = len;
        func_0011A370(((TB0_004C6E08 *)a->fB0)->f48, p, len);
    }
    p += len;
    res = a->f8->f38(p);
    if (res == 0) {
        err = 0x2F;
        func_L00_004F84C8(20, 0x92, 0xF8, 0, 0);
        goto fail;
    }
    p += a->f8->f3C(0, 0);
    if (func_L00_005080C8(func_L00_004FFF98(a), res) < 0) {
        err = 0x2F;
        func_L00_004F84C8(20, 0x92, 0x105, 0, 0);
        goto fail;
    }
    if (a->f5C != 0 && ((TB0_004C6E08 *)a->fB0)->fAC != res && (a->f100 & 8) == 0) {
        err = 0x2F;
        func_L00_004F84C8(20, 0x92, 0xC5, 0, 0);
        goto fail;
    }
    a->f54->f15C = res;
    res = *p++;
    if (res != 0) {
        err = 0x2F;
        func_L00_004F84C8(20, 0x92, 0x101, 0, 0);
        goto fail;
    }
    if (p != start + (s32)r) {
        func_L00_004F84C8(20, 0x92, 0x73, 0, 0);
        return -1;
    }
    return 1;
fail:
    func_L00_00505D50(a, 2, err);
    return -1;
}
