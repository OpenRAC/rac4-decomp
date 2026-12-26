/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BFBC0 (src/levels/39_multiplayer_menu/L39_004BF3A0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/levels.h"

 

/* OpenSSL's ssl23_get_cipher_by_char: `ssl3_num_ciphers` is ssl3_num_ciphers, `ssl3_get_cipher_by_char`
   ssl3_get_cipher_by_char, `ssl2_get_cipher_by_char` ssl2_get_cipher_by_char */
typedef struct SslCipher {
    s32 valid;
    const char *name;
    unsigned long id;
    u8 pad10[0x30 - 0x10];
} SslCipher;
extern u32 ssl3_num_ciphers(void);
extern SslCipher *ssl3_get_cipher_by_char(const u8 *);
extern SslCipher *ssl2_get_cipher_by_char(const u8 *);

/* Finds a cipher by its three-byte id, trying the SSLv3 list and then the SSLv2 list. Returns it
   or 0. */
SslCipher *ssl23_get_cipher_by_char(const u8 *bytes) {
    SslCipher probe, *cipher;
    unsigned long id;
    s32 n;

    n = ssl3_num_ciphers();
    id = 0x03000000 | ((unsigned long)bytes[0] << 16) | ((unsigned long)bytes[1] << 8) | (unsigned long)bytes[2];
    probe.id = id;
    cipher = ssl3_get_cipher_by_char(bytes);
    if (cipher == 0) {
        cipher = ssl2_get_cipher_by_char(bytes);
    }
    return cipher;
}
