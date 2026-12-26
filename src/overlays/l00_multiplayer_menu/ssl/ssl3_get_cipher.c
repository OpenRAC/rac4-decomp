/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x28];
} SslCipher;

extern SslCipher ssl3_cipher_table[];

/* Return the table record for an index below 0x23, counted from the end. */
SslCipher *ssl3_get_cipher(u32 index)
{
    if (index < 0x23)
        return &ssl3_cipher_table[0x22 - index];
    return 0;
}
