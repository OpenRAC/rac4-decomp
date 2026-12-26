/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_dispatch.h"
#include "names/pal/levels.h"

extern s32 ssl3_num_ciphers(void);
extern PalMenuDispatchRecord *ssl2_get_cipher_by_char(u8 *bytes);
extern PalMenuDispatchRecord *ssl3_get_cipher_by_char(u8 *bytes);

/* Finds a cipher by its three-byte id, trying the SSLv3 list and then the SSLv2 list. Returns it
   or 0. */
PalMenuDispatchRecord *ssl23_get_cipher_by_char(u8 *bytes)
{
    PalMenuDispatchRecord query;
    PalMenuDispatchRecord *found;

    ssl3_num_ciphers();
    {
        s64 first = bytes[0];
        s64 middle = bytes[1];
        s64 last = bytes[2];
        first <<= 16;
        middle <<= 8;
        first |= last;
        middle |= 0x03000000;
        query.f08 = first | middle;
    }
    found = ssl3_get_cipher_by_char(bytes);
    if (found == NULL) {
        found = ssl2_get_cipher_by_char(bytes);
    }
    return found;
}

s32 ssl3_put_cipher_by_char(PalMenuDispatchRecord *record, u8 *destination)
{
    if (destination != NULL) {
        s64 key = record->f08;

        if ((key & ((s64)0xFF00 << 16)) != 0x03000000) {
            return 0;
        }
        destination[0] = key >> 8;
        destination[1] = key;
    }
    return 2;
}
