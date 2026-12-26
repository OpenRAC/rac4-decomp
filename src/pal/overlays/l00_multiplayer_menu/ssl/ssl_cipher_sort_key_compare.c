/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[8];
    u64 key;
} MenuSortEntry;

/* Compare the low 24 bits of two record keys. */
s32 ssl_cipher_sort_key_compare(const void *left, const void *right)
{
    const MenuSortEntry *a = *(MenuSortEntry *const *)left;
    const MenuSortEntry *b = *(MenuSortEntry *const *)right;
    u64 first = a->key;
    u64 second = b->key;

    first &= 0xFFFFFF;
    second &= 0xFFFFFF;

    if (first == second)
        return 0;
    return first > second ? 1 : -1;
}
