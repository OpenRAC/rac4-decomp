/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_005115B8. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
} Number;

extern s32 bigint_grow_discard(s32, Number *);

/* Read big-endian bytes into the number's low-to-high limb array. */
s32 func_0040F138__pal(const u8 *bytes, s32 length, Number *number)
{
    s32 count;
    s32 full_words;
    s32 offset;
    s32 index;
    s32 length_used;
    const u8 *chunk;
    u64 *word;

    if (length == 0) {
        return 0x102;
    }
    index = (length + 7) / sizeof(u64);
    count = index != 0 ? index : 1;
    full_words = length / sizeof(u64);
    if (number->capacity < count) {
        s32 error = bigint_grow_discard(count + 1, number);
        if (error != 0) {
            return error;
        }
    }
    number->count = count;
    chunk = bytes + length - 1;
    word = number->words;

    for (index = 0; index < full_words; ++index) {
        *word = *chunk;
        for (offset = 1; offset < 8; ++offset) {
            *word |= (u64)chunk[-offset] << (8 * offset);
        }
        chunk -= 8;
        ++word;
    }

    length_used = full_words * 8;
    if (length_used < length) {
        length_used = length - length_used;
        *word = *chunk;
        for (offset = 1; offset < length_used; ++offset) {
            *word |= (u64)chunk[-offset] << (8 * offset);
        }
    }
    while (number->words[number->count - 1] == 0 && number->count > 1) {
        --number->count;
    }
    return 0;
}
