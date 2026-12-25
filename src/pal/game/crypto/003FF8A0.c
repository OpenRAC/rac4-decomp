/* cflags: @ee296 -O2 -G0 */
#include "pal/l00_hash_table.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern char D_003CCEC8[];

s32 func_003FF8A0__pal(PalMethodBuffer *object)
{
    object->data = D_003CCEC8;
    return 1;
}
