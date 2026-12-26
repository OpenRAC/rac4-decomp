#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { u8 pad[0x28]; } SslCipher;
extern SslCipher ssl2_cipher_table[];

/* Return the SSLv2 cipher at preference index or null outside the table. */
SslCipher *ssl2_get_cipher(u32 index) {
    if (index >= 8) {
        return 0;
    }
    return &ssl2_cipher_table[7 - index];
}
