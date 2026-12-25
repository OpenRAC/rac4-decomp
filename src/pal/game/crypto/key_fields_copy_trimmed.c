/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 *data;
    u32 length;
} ByteString;

extern s32 pool_alloc_copy(void *, ByteString *, u8 *, u32);

/* For each listed field offset, strips leading zero bytes from the source byte string and copies
   it into the destination record from the pool. Returns 0 or the allocation error. */
s32 key_fields_copy_trimmed(u8 *dst, u8 *src, u32 base, u32 *offsets, u32 count, void *pool)
{
    u32 i;
    ByteString field;
    ByteString *copy;
    s32 error;

    for (i = 0; i < count; i++) {
        copy = (ByteString *)(dst + (offsets[i] - base));
        field = *(ByteString *)(src + (offsets[i] - base));
        while (field.length != 0 && *field.data == 0) {
            field.length--;
            field.data++;
        }
        copy->length = field.length;
        error = pool_alloc_copy(pool, copy, field.data, field.length);
        if (error != 0) {
            return error;
        }
    }
    return 0;
}
