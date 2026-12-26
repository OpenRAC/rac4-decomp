/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004E1DC8). */
extern void *buf_mem_new(void);
extern void *evp_encode_ctx_new(void);
extern s32 BIO_gets(void *, char *, s32);
extern s32 buf_mem_grow(void *, s32);
extern s32 evp_decode_update(void *, u8 *, s32 *, u8 *, s32);
extern void evp_decode_init(void *);
extern s32 EVP_DecodeFinal(void *, u8 *, s32 *);
extern void crypto_free(void *);
extern void buf_mem_free(void *);
extern void evp_encode_ctx_free(void *);
extern s32 libc_strncmp(char *, char *, s32);
extern s32 libc_strlen(char *);
extern void *libc_strncpy(void *, void *, s32);
extern char str_begin[];
extern char pem_marker_line_end[];
extern char pem_end_marker_prefix[];

typedef struct BufMem {
    s32 f0;
    char *data;
    s32 f8;
} BufMem;

/* from OpenSSL's PEM_read_bio (crypto/pem/pem_lib.c) */
s32 PEM_read_bio(void *bp, char **out1, char **out2, char **out3, long *out4) {
    long len;
    s32 end = 0, i, k, bl = 0, hl = 0, nohead = 0, m;
    char buf[0x100];
    BufMem *nameB;
    BufMem *headerB;
    BufMem *dataB;
    BufMem *tmpB;
    void *ctx;

    nameB = buf_mem_new();
    nohead = 0;
    headerB = buf_mem_new();
    dataB = buf_mem_new();
    ctx = evp_encode_ctx_new();
    if (nameB == 0 || headerB == 0 || dataB == 0 || ctx == 0) {
        ERR_put_error(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    buf[0xFE] = 0;
    for (;;) {
        i = BIO_gets(bp, buf, 0xFE);
        if (i <= 0) {
            ERR_put_error(9, 0x6D, 0x6C, 0, 0);
            goto err;
        }
        while (i >= 0 && buf[i] <= ' ') i--;
        buf[++i] = '\n';
        buf[++i] = 0;
        if (libc_strncmp(buf, str_begin, 11) == 0) {
            i = libc_strlen(&buf[11]);
            if (libc_strncmp(&buf[11 + i - 6], pem_marker_line_end, 6) != 0) continue;
            if (!buf_mem_grow(nameB, i + 9)) {
                ERR_put_error(9, 0x6D, 0x21, 0, 0);
                goto err;
            }
            libc_strncpy(nameB->data, &buf[11], i - 6);
            nameB->data[i - 6] = 0;
            break;
        }
    }
    hl = 0;
    if (!buf_mem_grow(headerB, 256)) {
        ERR_put_error(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    headerB->data[0] = 0;
    for (;;) {
        i = BIO_gets(bp, buf, 0xFE);
        if (i <= 0) break;
        while (i >= 0 && buf[i] <= ' ') i--;
        buf[++i] = '\n';
        buf[++i] = 0;
        if (buf[0] == '\n') break;
        m = hl + i;
        if (!buf_mem_grow(headerB, m + 9)) {
            ERR_put_error(9, 0x6D, 0x21, 0, 0);
            goto err;
        }
        if (libc_strncmp(buf, pem_end_marker_prefix, 9) == 0) {
            nohead = 1;
            break;
        }
        libc_strncpy(headerB->data + hl, buf, i);
        headerB->data[m] = 0;
        hl = m;
    }
    bl = 0;
    if (!buf_mem_grow(dataB, 1024)) {
        ERR_put_error(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    dataB->data[0] = 0;
    if (!nohead) {
        for (;;) {
            i = BIO_gets(bp, buf, 0xFE);
            if (i <= 0) break;
            while (i >= 0 && buf[i] <= ' ') i--;
            buf[++i] = '\n';
            buf[++i] = 0;
            if (i != 65) end = 1;
            if (libc_strncmp(buf, pem_end_marker_prefix, 9) == 0) break;
            if (i > 65) break;
            if (!buf_mem_grow(dataB, i + bl + 9)) {
                ERR_put_error(9, 0x6D, 0x21, 0, 0);
                goto err;
            }
            libc_strncpy(dataB->data + bl, buf, i);
            dataB->data[bl + i] = 0;
            bl += i;
            if (end) {
                buf[0] = 0;
                i = BIO_gets(bp, buf, 0xFE);
                if (i <= 0) break;
                while (i >= 0 && buf[i] <= ' ') i--;
                buf[++i] = '\n';
                buf[++i] = 0;
                break;
            }
        }
    } else {
        tmpB = headerB;
        headerB = dataB;
        dataB = tmpB;
        bl = hl;
    }
    i = libc_strlen(nameB->data);
    if (libc_strncmp(buf, pem_end_marker_prefix, 9) != 0 ||
        libc_strncmp(nameB->data, &buf[9], i) != 0 ||
        libc_strncmp(&buf[9 + i], pem_marker_line_end, 6) != 0) {
        ERR_put_error(9, 0x6D, 0x66, 0, 0);
        goto err;
    }
    evp_decode_init(ctx);
    i = evp_decode_update(ctx, (u8 *)dataB->data, &bl, (u8 *)dataB->data, bl);
    if (i < 0) {
        ERR_put_error(9, 0x6D, 0x64, 0, 0);
        goto err;
    }
    i = EVP_DecodeFinal(ctx, (u8 *)&dataB->data[bl], &k);
    if (i < 0) {
        ERR_put_error(9, 0x6D, 0x64, 0, 0);
        goto err;
    }
    bl += k;
    if (bl == 0) goto err;
    len = bl;
    *out1 = nameB->data;
    *out2 = headerB->data;
    *out3 = dataB->data;
    *out4 = len;
    crypto_free(nameB);
    crypto_free(headerB);
    crypto_free(dataB);
    evp_encode_ctx_free(ctx);
    return 1;
err:
    if (ctx != 0) evp_encode_ctx_free(ctx);
    if (nameB != 0) {
        buf_mem_free(nameB);
        buf_mem_free(headerB);
    }
    if (dataB != 0) buf_mem_free(dataB);
    return 0;
}
