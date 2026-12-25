/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_00511188. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
} Number;

extern s32 bigint_grow_keep(s32, Number *);

/* Add a single 64-bit limb, extending the number on carry. */
s32 func_0040ED08__pal(u64 addend, Number *number)
{
    u64 *words = number->words;
    s32 index;
    s32 count;

    words[0] += addend;
    if (words[0] >= addend) {
        return 0;
    }

    count = number->count;
    for (index = 1; index < count; ++index) {
        ++words[index];
        if (words[index] != 0) {
            return 0;
        }
    }

    ++count;
    if (number->capacity < count) {
        s32 error = bigint_grow_keep(count + 1, number);
        if (error != 0) {
            return error;
        }
    }
    number->words[index] = 1;
    number->count = count;
    return 0;
}
