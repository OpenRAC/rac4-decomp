/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004DA368 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct S20_004DA368 {
    /* 0x00 */ s32 ibuf_size;
    /* 0x04 */ s32 obuf_size;
    /* 0x08 */ char *ibuf;
    /* 0x0C */ s32 ibuf_len;
    /* 0x10 */ s32 ibuf_off;
    /* 0x14 */ char *obuf;
    /* 0x18 */ s32 obuf_len;
    /* 0x1C */ s32 obuf_off;
} S20_004DA368;

typedef struct S_004DA368 {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ S20_004DA368 *ptr;
    /* 0x24 */ void *next_bio;
} S_004DA368;

extern void func_L00_004F7228(); /* declared in func_L39_004DA008 with its struct type */
extern s32 func_L00_00516AB0(void *, const char *, s32);
extern void func_L00_00516E90(); /* declared in func_L39_004DA008 with its struct type */
extern void *func_0011A370(void *, void *, s32);
extern void *func_L00_004FACD8(s32);
extern void func_L00_004FAD28(void *);
extern long func_L00_00516C48(void *, s32, long, void *);
extern s32 func_L00_00516C28(void *, s32, s32, s32);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

/* OpenSSL 0.9.x crypto/bio/bf_buff.c, buffer_ctrl */
long func_L00_00516168(S_004DA368 *b, s32 cmd, long num, void *ptr) {
    void *dbio;
    S20_004DA368 *ctx;
    long ret = 1;
    char *p1;
    char *p2;
    s32 r;
    s32 i;
    s32 *ip;
    s32 ibs;
    s32 obs;

    ctx = b->ptr;

    switch (cmd) {
    case 1:
        ctx->ibuf_off = 0;
        ctx->ibuf_len = 0;
        ctx->obuf_off = 0;
        ctx->obuf_len = 0;
        ret = func_L00_00516C48(b->next_bio, cmd, num, ptr);
        break;
    case 3:
        ret = ctx->obuf_len;
        break;
    case 0x74:
        ret = 0;
        p1 = ctx->ibuf;
        for (i = ctx->ibuf_off; i < ctx->ibuf_len; i++) {
            if (p1[i] == '\n') {
                ret++;
            }
        }
        break;
    case 13:
        ret = ctx->obuf_len;
        if (ret == 0) {
            ret = func_L00_00516C48(b->next_bio, cmd, num, ptr);
        }
        break;
    case 10:
        ret = ctx->ibuf_len;
        if (ret == 0) {
            ret = func_L00_00516C48(b->next_bio, cmd, num, ptr);
        }
        break;
    case 0x7A:
        if (num > ctx->ibuf_size) {
            p1 = func_L00_004FACD8((s32)num);
            if (p1 == 0) {
                goto malloc_error;
            }
            if (ctx->ibuf != 0) {
                func_L00_004FAD28(ctx->ibuf);
            }
            ctx->ibuf = p1;
        }
        ctx->ibuf_off = 0;
        ctx->ibuf_len = (s32)num;
        func_0011A370(ctx->ibuf, ptr, (s32)num);
        ret = 1;
        break;
    case 0x75:
        if (ptr != 0) {
            ip = (s32 *)ptr;
            if (*ip == 0) {
                ibs = (s32)num;
                obs = ctx->obuf_size;
            } else {
                ibs = ctx->ibuf_size;
                obs = (s32)num;
            }
        } else {
            ibs = (s32)num;
            obs = (s32)num;
        }
        p1 = ctx->ibuf;
        p2 = ctx->obuf;
        if (ibs > 0x400 && ibs != ctx->ibuf_size) {
            p1 = func_L00_004FACD8((s32)num);
            if (p1 == 0) {
                goto malloc_error;
            }
        }
        if (obs > 0x400 && obs != ctx->obuf_size) {
            p2 = func_L00_004FACD8((s32)num);
            if (p2 == 0) {
                if (p1 != ctx->ibuf) {
                    func_L00_004FAD28(p1);
                }
                goto malloc_error;
            }
        }
        if (ctx->ibuf != p1) {
            func_L00_004FAD28(ctx->ibuf);
            ctx->ibuf = p1;
            ctx->ibuf_off = 0;
            ctx->ibuf_len = 0;
            ctx->ibuf_size = ibs;
        }
        if (ctx->obuf != p2) {
            func_L00_004FAD28(ctx->obuf);
            ctx->obuf = p2;
            ctx->obuf_off = 0;
            ctx->obuf_len = 0;
            ctx->obuf_size = obs;
        }
        break;
    case 0x65:
        func_L00_004F7228(b);
        ret = func_L00_00516C48(b->next_bio, cmd, num, ptr);
        func_L00_00516E90(b);
        break;
    case 11:
        if (ctx->obuf_len > 0) {
            for (;;) {
                func_L00_004F7228(b);
                if (ctx->obuf_len > ctx->obuf_off) {
                    r = func_L00_00516AB0(b->next_bio, &ctx->obuf[ctx->obuf_off], ctx->obuf_len - ctx->obuf_off);
                    func_L00_00516E90(b);
                    if (r <= 0) {
                        return r;
                    }
                    ctx->obuf_off += r;
                } else {
                    ctx->obuf_len = 0;
                    ctx->obuf_off = 0;
                    ret = 1;
                    break;
                }
            }
        }
        ret = func_L00_00516C48(b->next_bio, cmd, num, ptr);
        break;
    case 12:
        dbio = ptr;
        if (!func_L00_00516C28(dbio, 0x75, ctx->ibuf_size, 0) ||
            !func_L00_00516C28(dbio, 0x75, ctx->obuf_size, 1)) {
            ret = 0;
        }
        break;
    default:
        ret = func_L00_00516C48(b->next_bio, cmd, num, ptr);
        break;
    }
    return ret;
malloc_error:
    func_L00_004F84C8(0x20, 0x6B, 0x21, 0, 0);
    return 0;
}
