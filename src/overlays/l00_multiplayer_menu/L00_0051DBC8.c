/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004E1DC8). */
extern void *func_L00_00516F10(void);
extern void *func_L00_00540338(void);
extern s32 func_L00_005376A8(void *, char *, s32);
extern s32 func_L00_00516FC0(void *, s32);
extern s32 func_L00_005403D0(void *, u8 *, s32 *, u8 *, s32);
extern void func_L00_005403B8(void *);
extern s32 func_L00_00540780(void *, u8 *, s32 *);
extern void func_L00_004FAD28(void *);
extern void func_L00_00516F68(void *);
extern void func_L00_00540398(void *);
extern s32 func_0011AE00(char *, char *, s32);
extern s32 func_0011AB04(char *);
extern void *func_0011AFC8(void *, void *, s32);
extern char D_004AE2D8[];
extern char D_004AE2E8[];
extern char D_004AE2F0[];

typedef struct Type2 {
    s32 f0;
    char *f4;
    s32 f8;
} Type2;

/* from OpenSSL's PEM_read_bio (crypto/pem/pem_lib.c) */
s32 func_L00_0051DBC8(void *bp, char **out1, char **out2, char **out3, long *out4) {
    long len;
    s32 end = 0, i, k, bl = 0, hl = 0, nohead = 0, m;
    char buf[0x100];
    Type2 *nameB;
    Type2 *headerB;
    Type2 *dataB;
    Type2 *tmpB;
    void *ctx;

    nameB = func_L00_00516F10();
    nohead = 0;
    headerB = func_L00_00516F10();
    dataB = func_L00_00516F10();
    ctx = func_L00_00540338();
    if (nameB == 0 || headerB == 0 || dataB == 0 || ctx == 0) {
        func_L00_004F84C8(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    buf[0xFE] = 0;
    for (;;) {
        i = func_L00_005376A8(bp, buf, 0xFE);
        if (i <= 0) {
            func_L00_004F84C8(9, 0x6D, 0x6C, 0, 0);
            goto err;
        }
        while (i >= 0 && buf[i] <= ' ') i--;
        buf[++i] = '\n';
        buf[++i] = 0;
        if (func_0011AE00(buf, D_004AE2D8, 11) == 0) {
            i = func_0011AB04(&buf[11]);
            if (func_0011AE00(&buf[11 + i - 6], D_004AE2E8, 6) != 0) continue;
            if (!func_L00_00516FC0(nameB, i + 9)) {
                func_L00_004F84C8(9, 0x6D, 0x21, 0, 0);
                goto err;
            }
            func_0011AFC8(nameB->f4, &buf[11], i - 6);
            nameB->f4[i - 6] = 0;
            break;
        }
    }
    hl = 0;
    if (!func_L00_00516FC0(headerB, 256)) {
        func_L00_004F84C8(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    headerB->f4[0] = 0;
    for (;;) {
        i = func_L00_005376A8(bp, buf, 0xFE);
        if (i <= 0) break;
        while (i >= 0 && buf[i] <= ' ') i--;
        buf[++i] = '\n';
        buf[++i] = 0;
        if (buf[0] == '\n') break;
        m = hl + i;
        if (!func_L00_00516FC0(headerB, m + 9)) {
            func_L00_004F84C8(9, 0x6D, 0x21, 0, 0);
            goto err;
        }
        if (func_0011AE00(buf, D_004AE2F0, 9) == 0) {
            nohead = 1;
            break;
        }
        func_0011AFC8(headerB->f4 + hl, buf, i);
        headerB->f4[m] = 0;
        hl = m;
    }
    bl = 0;
    if (!func_L00_00516FC0(dataB, 1024)) {
        func_L00_004F84C8(9, 0x6D, 0x21, 0, 0);
        goto err;
    }
    dataB->f4[0] = 0;
    if (!nohead) {
        for (;;) {
            i = func_L00_005376A8(bp, buf, 0xFE);
            if (i <= 0) break;
            while (i >= 0 && buf[i] <= ' ') i--;
            buf[++i] = '\n';
            buf[++i] = 0;
            if (i != 65) end = 1;
            if (func_0011AE00(buf, D_004AE2F0, 9) == 0) break;
            if (i > 65) break;
            if (!func_L00_00516FC0(dataB, i + bl + 9)) {
                func_L00_004F84C8(9, 0x6D, 0x21, 0, 0);
                goto err;
            }
            func_0011AFC8(dataB->f4 + bl, buf, i);
            dataB->f4[bl + i] = 0;
            bl += i;
            if (end) {
                buf[0] = 0;
                i = func_L00_005376A8(bp, buf, 0xFE);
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
    i = func_0011AB04(nameB->f4);
    if (func_0011AE00(buf, D_004AE2F0, 9) != 0 ||
        func_0011AE00(nameB->f4, &buf[9], i) != 0 ||
        func_0011AE00(&buf[9 + i], D_004AE2E8, 6) != 0) {
        func_L00_004F84C8(9, 0x6D, 0x66, 0, 0);
        goto err;
    }
    func_L00_005403B8(ctx);
    i = func_L00_005403D0(ctx, (u8 *)dataB->f4, &bl, (u8 *)dataB->f4, bl);
    if (i < 0) {
        func_L00_004F84C8(9, 0x6D, 0x64, 0, 0);
        goto err;
    }
    i = func_L00_00540780(ctx, (u8 *)&dataB->f4[bl], &k);
    if (i < 0) {
        func_L00_004F84C8(9, 0x6D, 0x64, 0, 0);
        goto err;
    }
    bl += k;
    if (bl == 0) goto err;
    len = bl;
    *out1 = nameB->f4;
    *out2 = headerB->f4;
    *out3 = dataB->f4;
    *out4 = len;
    func_L00_004FAD28(nameB);
    func_L00_004FAD28(headerB);
    func_L00_004FAD28(dataB);
    func_L00_00540398(ctx);
    return 1;
err:
    if (ctx != 0) func_L00_00540398(ctx);
    if (nameB != 0) {
        func_L00_00516F68(nameB);
        func_L00_00516F68(headerB);
    }
    if (dataB != 0) func_L00_00516F68(dataB);
    return 0;
}
