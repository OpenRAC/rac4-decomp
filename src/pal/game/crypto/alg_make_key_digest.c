/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    void *f0;
    void *f4;
} Pair;

extern char D_003CD228[];
extern s32 crypto_pool_alloc(void *, void **, s32);
extern s32 key_fields_copy_trimmed(void *, s32, void *, Pair *, s32, void *);
extern s32 entry_list_append(void *, s32, void *);

/* Allocates a 16-byte record from the context, fills it from source and lists it under D_003CD228.
   Returns 0 or an error. */
s32 alg_make_key_digest(void *context, s32 source)
{
    u64 keys[2];
    Pair pair;
    void *record;
    s32 result;

    result = crypto_pool_alloc(context, &record, 0x10);
    if (result == 0) {
        pair.f0 = &keys[0];
        pair.f4 = &keys[1];
        result = key_fields_copy_trimmed(record, source, keys, &pair, 2, context);
        if (result == 0) {
            result = entry_list_append(context, (s32)D_003CD228, record);
        }
    }
    return result;
}
