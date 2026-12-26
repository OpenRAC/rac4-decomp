/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    void *data;
    s32 length;
} ByteString;

extern s32 mem_compare_checked(void *, void *, s32);

/* Returns 1 when two length-prefixed byte strings have the same length and bytes, else 0. */
s32 bytes_equal_len_prefixed(ByteString *a, ByteString *b)
{
    s32 equal = 0;

    if (a->length == b->length) {
        equal = mem_compare_checked(a->data, b->data, a->length) == 0;
    }
    return equal;
}
