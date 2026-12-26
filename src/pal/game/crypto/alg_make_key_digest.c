/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    void *first_key;
    void *second_key;
} KeyDigestRecord;

extern char alg_key_digest_type[];
extern s32 crypto_pool_alloc(void *, void **, s32);
extern s32 key_fields_copy_trimmed(void *, s32, void *, KeyDigestRecord *, s32, void *);
extern s32 entry_list_append(void *, s32, void *);

/* Allocates a 16-byte record from the context, fills it from source and lists it under `alg_key_digest_type`.
   Returns 0 or an error. */
s32 alg_make_key_digest(void *context, s32 source)
{
    u64 keys[2];
    KeyDigestRecord pair;
    void *record;
    s32 result;

    result = crypto_pool_alloc(context, &record, 0x10);
    if (result == 0) {
        pair.first_key = &keys[0];
        pair.second_key = &keys[1];
        result = key_fields_copy_trimmed(record, source, keys, &pair, 2, context);
        if (result == 0) {
            result = entry_list_append(context, (s32)alg_key_digest_type, record);
        }
    }
    return result;
}
