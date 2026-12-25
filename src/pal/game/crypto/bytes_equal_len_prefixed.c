/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    void *f0;
    s32 f4;
} Buffer;

extern s32 mem_compare_checked(void *, void *, s32);

/* Returns 1 when two length-prefixed byte strings have the same length and bytes, else 0. */
s32 bytes_equal_len_prefixed(Buffer *a, Buffer *b)
{
    s32 equal = 0;

    if (a->f4 == b->f4) {
        equal = mem_compare_checked(a->f0, b->f0, a->f4) == 0;
    }
    return equal;
}
