/* cflags: @ee296 -O2 -G0 */
#include "pal/l00_hash_table.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern char D_003CCEE0[];

s32 func_003FFB10__pal(PalMethodBuffer *object)
{
    object->data = D_003CCEE0;
    return 1;
}
