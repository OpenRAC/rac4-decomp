/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern char rsa_private_key_id[];
extern s32 alg_fetch_or_make_entry(void *, u32 **, char *);
extern s32 crypto_pool_alloc(void *, u32 **, s32);

/* Fetches or builds the `rsa_private_key_id` entry of the context and copies its four words into a new
   16-byte record stored in *out. */
s32 alg_copy_key_entry(u32 **out, void *context)
{
    u32 *entry;
    s32 result;

    result = alg_fetch_or_make_entry(context, &entry, rsa_private_key_id);
    if (result != 0) {
        return result;
    }
    result = crypto_pool_alloc(context, out, 0x10);
    if (result != 0) {
        return result;
    }
    (*out)[0] = entry[0];
    (*out)[1] = entry[1];
    (*out)[2] = entry[2];
    (*out)[3] = entry[3];
    return result;
}
