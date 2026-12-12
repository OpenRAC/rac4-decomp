/* cflags: @ee29 -O2 -G0 */
/* Ported from func_L39_004CB258 in OpenRAC rac3-decomp (src/levels/39_multiplayer_menu/L39_004CB258.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"

/* OpenSSL's func_L39_004CB258 (ssl_ciph.c), a variant that takes the key lengths from algorithm2 */
typedef struct {
    s32 valid;
    char *name;
    unsigned long id;
    unsigned long algorithms;
    unsigned long algorithm2;
} C_004CB258;

extern char D_004ACDB0[];
extern char D_004ACDB8[];
extern char D_004ACC18[];
extern char D_004ACC10[];
extern char D_004ACDC0[];
extern char D_004ACDC8[];
extern char D_004ACC40[];
extern char D_004ACDD0[];
extern char D_004ACDD8[];
extern char D_004ACDE0[];
extern char D_004ACDF0[];
extern char D_004ACCD8[];
extern char D_004ACCA0[];
extern char D_004ACDF8[];
extern char D_004ACC98[];
extern char D_004ACC90[];
extern char D_004ACC88[];
extern char D_004ACC80[];
extern char D_004ACC78[];
extern char D_004ACC60[];
extern char D_004ACC58[];
extern char D_004ACE00[];
extern char *D_00499CFC __attribute__((section(".data")));

extern s32 func_0011D920(void *, char *, ...);
extern char *func_0011A9EC(char *, char *);
extern void *func_L00_004FACD8(s32);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

char *func_L00_00507058(C_004CB258 *cipher, char *buf, s32 len) {
    s32 is_export, kl;
    char *ver, *exp;
    char *kx, *au, *enc, *mac;
    unsigned long alg, alg2;
    char encbuf[16];
    char kxbuf[32];

    alg = cipher->algorithms;
    alg2 = cipher->algorithm2;

    is_export = (s32)(alg >> 20) & 1;
    exp = is_export ? D_004ACDB0 : D_004ACDB8;

    if (alg & 0x400000)
        ver = D_004ACC18;
    else if (alg & 0x800000)
        ver = D_004ACC10;
    else
        ver = D_004ACDC0;

    switch (alg & 0x1F) {
    case 0x1:
        if (is_export) {
            func_0011D920(kxbuf, D_004ACDC8, (s32)(alg2 & 0xFF00));
            kx = kxbuf;
        } else {
            kx = D_004ACC40;
        }
        break;
    case 0x2:
        kx = D_004ACDD0;
        break;
    case 0x4:
        kx = D_004ACDD8;
        break;
    case 0x8:
        kx = D_004ACDE0;
        break;
    case 0x10:
        if (is_export) {
            func_0011D920(kxbuf, D_004ACDF0, (s32)(alg2 & 0xFF00));
            kx = kxbuf;
        } else {
            kx = D_004ACCD8;
        }
        break;
    default:
        kx = D_004ACDC0;
        break;
    }

    switch (alg & 0x3E0) {
    case 0x20:
        au = D_004ACC40;
        break;
    case 0x40:
        au = D_004ACCA0;
        break;
    case 0x200:
        au = D_004ACCD8;
        break;
    case 0x80:
    case 0x100:
        au = D_004ACDF8;
        break;
    default:
        au = D_004ACDC0;
        break;
    }

    kl = (s32)(alg2 & 0xFF) * 8;
    switch (alg & 0x1FC00) {
    case 0x400:
        if (kl == 0 || kl > 56)
            kl = 56;
        enc = D_004ACC98;
        break;
    case 0x800:
        if (kl == 0)
            kl = 168;
        enc = D_004ACC90;
        break;
    case 0x1000:
        if (kl == 0)
            kl = 128;
        enc = D_004ACC88;
        break;
    case 0x2000:
        if (kl == 0)
            kl = 128;
        enc = D_004ACC80;
        break;
    case 0x4000:
        if (kl == 0)
            kl = 128;
        enc = D_004ACC78;
        break;
    case 0x8000:
        kl = -1;
        enc = D_004ACDE0;
        break;
    case 0x10000:
        kl = -1;
        enc = D_004ACDF8;
        break;
    default:
        kl = -1;
        enc = D_004ACDC0;
        break;
    }

    switch (alg & 0x60000) {
    case 0x20000:
        mac = D_004ACC60;
        break;
    case 0x40000:
        mac = D_004ACC58;
        break;
    default:
        mac = D_004ACDC0;
        break;
    }

    if (buf == 0) {
        buf = func_L00_004FACD8(128);
        if (buf == 0) {
            func_L00_004F84C8(20, 0xD8, 0x21, 0, 0);
            return 0;
        }
    } else if (len < 128) {
        func_L00_004F84C8(20, 0xD8, 0x10, 0, 0);
        return 0;
    }

    if (kl <= 0)
        func_0011A9EC(encbuf, enc);
    else
        func_0011D920(encbuf, D_004ACE00, enc, kl);

    func_0011D920(buf, D_00499CFC, cipher->name, ver, kx, au, encbuf, mac, exp);
    return buf;
}
