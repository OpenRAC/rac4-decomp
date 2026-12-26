/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern char alg_iv_loader_hook_id[];
extern s32 entry_list_append(void *, s32, void *);
extern s32 crypto_pool_alloc(void *, void *, s32);
extern s32 pool_alloc_copy(void *, s32 *, s32, s32);
extern s32 cipher_session_load_iv();

/* Copies the key bytes described by type into a 12-byte record, registers an IV loader for it
   and lists it under method. Returns 0 or an error. */
s32 alg_register_key_info_12(s32 method, void *context, s32 *source)
{
    s32 *record;
    s32 *loader;
    s32 result;

    result = crypto_pool_alloc(context, &record, 0xC);
    if (result != 0) {
        return result;
    }
    result = pool_alloc_copy(context, record, source[0], source[1]);
    if (result != 0) {
        return result;
    }
    record[1] = source[1];
    record[2] = source[2];
    result = crypto_pool_alloc(context, &loader, 8);
    if (result != 0) {
        return result;
    }
    loader[0] = (s32)record;
    loader[1] = (s32)cipher_session_load_iv;
    result = entry_list_append(context, (s32)alg_iv_loader_hook_id, loader);
    if (result != 0) {
        return result;
    }
    return entry_list_append(context, method, record);
}
