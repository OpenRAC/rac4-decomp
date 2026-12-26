/* cflags: @ee29 -O2 -G0 */
/* Ported from func_L39_004CB258 in OpenRAC rac3-decomp (src/levels/39_multiplayer_menu/L39_004CB258.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* OpenSSL's func_L39_004CB258 (ssl_ciph.c), a variant that takes the key lengths from algorithm2 */
typedef struct {
    s32 valid;
    char *name;
    unsigned long id;
    unsigned long algorithms;
    unsigned long algorithm2;
} SslCipher;

extern char str_export[];
extern char ssl_cipher_no_export_text[];
extern char str_sslv2_2[];
extern char str_sslv3_2[];
extern char str_unknown_2[];
extern char str_rsa_2[];
extern char str_rsa[];
extern char str_rsa_3[];
extern char str_dss_2[];
extern char str_fortezza[];
extern char str_dsa[];
extern char ssl_cipher_dh_label[];
extern char str_dss[];
extern char str_none_4[];
extern char str_des[];
extern char str_3_des[];
extern char str_cipher_rc4[];
extern char ssl_cipher_rc2_label[];
extern char str_idea[];
extern char str_digest_md5[];
extern char str_sha1_2[];
extern char ssl_cipher_key_bits_format[];
extern char *ssl_cipher_description_format __attribute__((section(".data")));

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
    export_text = is_export ? str_export : ssl_cipher_no_export_text;

    if (algorithms & 0x400000)
        version_text = str_sslv2_2;
    else if (algorithms & 0x800000)
        version_text = str_sslv3_2;
    else
        version_text = str_unknown_2;

    switch (algorithms & 0x1F) {
    case 0x1:
        if (is_export) {
            libc_sprintf(key_exchange_buffer, str_rsa_2, (s32)(strength_bits & 0xFF00));
            key_exchange_text = key_exchange_buffer;
        } else {
            key_exchange_text = str_rsa;
        }
        break;
    case 0x2:
        key_exchange_text = str_rsa_3;
        break;
    case 0x4:
        key_exchange_text = str_dss_2;
        break;
    case 0x8:
        key_exchange_text = str_fortezza;
        break;
    case 0x10:
        if (is_export) {
            libc_sprintf(key_exchange_buffer, str_dsa, (s32)(strength_bits & 0xFF00));
            key_exchange_text = key_exchange_buffer;
        } else {
            key_exchange_text = ssl_cipher_dh_label;
        }
        break;
    default:
        key_exchange_text = str_unknown_2;
        break;
    }

    switch (algorithms & 0x3E0) {
    case 0x20:
        auth_text = str_rsa;
        break;
    case 0x40:
        auth_text = str_dss;
        break;
    case 0x200:
        auth_text = ssl_cipher_dh_label;
        break;
    case 0x80:
    case 0x100:
        auth_text = str_none_4;
        break;
    default:
        auth_text = str_unknown_2;
        break;
    }

    key_bits = (s32)(strength_bits & 0xFF) * 8;
    switch (algorithms & 0x1FC00) {
    case 0x400:
        if (key_bits == 0 || key_bits > 56)
            key_bits = 56;
        cipher_text = str_des;
        break;
    case 0x800:
        if (key_bits == 0)
            key_bits = 168;
        cipher_text = str_3_des;
        break;
    case 0x1000:
        if (key_bits == 0)
            key_bits = 128;
        cipher_text = str_cipher_rc4;
        break;
    case 0x2000:
        if (key_bits == 0)
            key_bits = 128;
        cipher_text = ssl_cipher_rc2_label;
        break;
    case 0x4000:
        if (key_bits == 0)
            key_bits = 128;
        cipher_text = str_idea;
        break;
    case 0x8000:
        key_bits = -1;
        cipher_text = str_fortezza;
        break;
    case 0x10000:
        key_bits = -1;
        cipher_text = str_none_4;
        break;
    default:
        key_bits = -1;
        cipher_text = str_unknown_2;
        break;
    }

    switch (algorithms & 0x60000) {
    case 0x20000:
        mac_text = str_digest_md5;
        break;
    case 0x40000:
        mac_text = str_sha1_2;
        break;
    default:
        mac_text = str_unknown_2;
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
        libc_sprintf(cipher_buffer, ssl_cipher_key_bits_format, cipher_text, key_bits);

    libc_sprintf(buf, ssl_cipher_description_format, cipher->name, version_text, key_exchange_text, auth_text, cipher_buffer, mac_text, export_text);
    return buf;
}
