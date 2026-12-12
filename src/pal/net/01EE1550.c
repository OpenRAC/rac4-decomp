/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 value;
    s32 length;
    u8 key[16];
} Entry;

extern Entry D_0016AA98[];
extern s32 func_0011A2DC(const void *, const void *, s32);

/* Find a table value by key length and contents. */
s32 func_01EE1550__pal(const void *key, s32 length)
{
    Entry *e = D_0016AA98;

    while (e->value) {
        if (length == e->length && func_0011A2DC(key, e->key, length) == 0) {
            return e->value;
        }
        e++;
    }
    return 0;
}
