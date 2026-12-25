/* cflags: -O2 -G0 -fno-strict-aliasing @ee296 @eeas */
#include "common.h"
#include "names/game.h"

/* A big number: room, words in use, the words from the lowest up. */
typedef struct { s32 capacity; s32 count; unsigned long *words; } BigInt;

/* Writes a big number as big endian bytes without leading zeros (one 0 byte for the value 0) and
   stores their count. Returns 0x104 for a number without words and 0x105 for a buffer that is
   too small. */
s32 bigint_to_bytes(void *number, u32 size, u32 *length, u8 *bytes) {
    BigInt *num = number;
    s32 n = num->count;
    unsigned long *p;
    unsigned long word;
    s32 i;
    s32 k;
    u8 byte;

    *length = n * 8;
    p = &num->words[n - 1];
    word = *p--;
    i = 7;
    byte = (word >> 56) & 0xFF;
    if (byte == 0) {
        do {
            i--;
            (*length)--;
            byte = (word >> (i * 8)) & 0xFF;
        } while (i > 0 && byte == 0);
        if (byte == 0) {
            if (*length != 1) {
                return 0x104;
            }
            if (size < *length) {
                return 0x105;
            }
            *bytes = 0;
            return 0;
        }
    }
    if (size < *length) {
        return 0x105;
    }
    *bytes++ = byte;
    for (k = i - 1; k >= 0; k--) {
        *bytes++ = (word >> (k * 8)) & 0xFF;
    }
    for (i = 1; i < n; i++) {
        word = *p--;
        *bytes++ = (word >> 56) & 0xFF;
        *bytes++ = (word >> 48) & 0xFF;
        *bytes++ = (word >> 40) & 0xFF;
        *bytes++ = (word >> 32) & 0xFF;
        *bytes++ = (word >> 24) & 0xFF;
        *bytes++ = (word >> 16) & 0xFF;
        *bytes++ = (word >> 8) & 0xFF;
        *bytes++ = word & 0xFF;
    }
    return 0;
}
