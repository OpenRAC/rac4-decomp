/* cflags: @ee29 -O2 -G0 */
/* Ported from func_L39_004CB258 in OpenRAC rac3-decomp (src/levels/39_multiplayer_menu/L39_004CB258.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* OpenSSL's func_L39_004CB258 (ssl_ciph.c), a variant that takes the key lengths from algorithm2 */
typedef struct {
    s32 valid;
    char *name;
    unsigned long id;
    unsigned long algorithms;
    unsigned long algorithm2;
} SslCipher;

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

extern s32 libc_sprintf(void *, char *, ...);
extern char *libc_strcpy(char *, char *);
extern void *crypto_malloc(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Writes a one-line text description of a cipher (name, protocol version, key exchange,
   authentication, encryption with key bits, MAC, export mark) into buf, allocating 128 bytes
   when buf is 0. Returns the string, or 0 after reporting an error. */
char *SSL_CIPHER_description(SslCipher *cipher, char *buf, s32 buf_size) {
    s32 is_export, key_bits;
    char *version_text, *export_text;
    char *key_exchange_text, *auth_text, *cipher_text, *mac_text;
    unsigned long algorithms, strength_bits;
    char cipher_buffer[16];
    char key_exchange_buffer[32];

    algorithms = cipher->algorithms;
    strength_bits = cipher->algorithm2;

    is_export = (s32)(algorithms >> 20) & 1;
    export_text = is_export ? D_004ACDB0 : D_004ACDB8;

    if (algorithms & 0x400000)
        version_text = D_004ACC18;
    else if (algorithms & 0x800000)
        version_text = D_004ACC10;
    else
        version_text = D_004ACDC0;

    switch (algorithms & 0x1F) {
    case 0x1:
        if (is_export) {
            libc_sprintf(key_exchange_buffer, D_004ACDC8, (s32)(strength_bits & 0xFF00));
            key_exchange_text = key_exchange_buffer;
        } else {
            key_exchange_text = D_004ACC40;
        }
        break;
    case 0x2:
        key_exchange_text = D_004ACDD0;
        break;
    case 0x4:
        key_exchange_text = D_004ACDD8;
        break;
    case 0x8:
        key_exchange_text = D_004ACDE0;
        break;
    case 0x10:
        if (is_export) {
            libc_sprintf(key_exchange_buffer, D_004ACDF0, (s32)(strength_bits & 0xFF00));
            key_exchange_text = key_exchange_buffer;
        } else {
            key_exchange_text = D_004ACCD8;
        }
        break;
    default:
        key_exchange_text = D_004ACDC0;
        break;
    }

    switch (algorithms & 0x3E0) {
    case 0x20:
        auth_text = D_004ACC40;
        break;
    case 0x40:
        auth_text = D_004ACCA0;
        break;
    case 0x200:
        auth_text = D_004ACCD8;
        break;
    case 0x80:
    case 0x100:
        auth_text = D_004ACDF8;
        break;
    default:
        auth_text = D_004ACDC0;
        break;
    }

    key_bits = (s32)(strength_bits & 0xFF) * 8;
    switch (algorithms & 0x1FC00) {
    case 0x400:
        if (key_bits == 0 || key_bits > 56)
            key_bits = 56;
        cipher_text = D_004ACC98;
        break;
    case 0x800:
        if (key_bits == 0)
            key_bits = 168;
        cipher_text = D_004ACC90;
        break;
    case 0x1000:
        if (key_bits == 0)
            key_bits = 128;
        cipher_text = D_004ACC88;
        break;
    case 0x2000:
        if (key_bits == 0)
            key_bits = 128;
        cipher_text = D_004ACC80;
        break;
    case 0x4000:
        if (key_bits == 0)
            key_bits = 128;
        cipher_text = D_004ACC78;
        break;
    case 0x8000:
        key_bits = -1;
        cipher_text = D_004ACDE0;
        break;
    case 0x10000:
        key_bits = -1;
        cipher_text = D_004ACDF8;
        break;
    default:
        key_bits = -1;
        cipher_text = D_004ACDC0;
        break;
    }

    switch (algorithms & 0x60000) {
    case 0x20000:
        mac_text = D_004ACC60;
        break;
    case 0x40000:
        mac_text = D_004ACC58;
        break;
    default:
        mac_text = D_004ACDC0;
        break;
    }

    if (buf == 0) {
        buf = crypto_malloc(128);
        if (buf == 0) {
            ERR_put_error(20, 0xD8, 0x21, 0, 0);
            return 0;
        }
    } else if (buf_size < 128) {
        ERR_put_error(20, 0xD8, 0x10, 0, 0);
        return 0;
    }

    if (key_bits <= 0)
        libc_strcpy(cipher_buffer, cipher_text);
    else
        libc_sprintf(cipher_buffer, D_004ACE00, cipher_text, key_bits);

    libc_sprintf(buf, D_00499CFC, cipher->name, version_text, key_exchange_text, auth_text, cipher_buffer, mac_text, export_text);
    return buf;
}
