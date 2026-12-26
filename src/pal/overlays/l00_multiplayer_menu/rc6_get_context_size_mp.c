/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

s32 rc6_get_context_size_mp(u32 *size, void *unused, const s32 *rounds)
{
    if (*rounds != 20) {
        return 9;
    }
    *size = 196;
    return 0;
}

s32 rc6_encrypt_method_reject_decrypt_mp_menu(void)
{
    return 9;
}

/* Stores 16 in size_out and returns 0; self is unused. */
s32 cipher_get_block_size_mp(void *context, s32 *size)
{
    *size = 16;
    return 0;
}

s32 rc6_decrypt_context_size_mp_menu(u32 *size, void *unused, const s32 *rounds)
{
    if (*rounds != 20) {
        return 9;
    }
    *size = 196;
    return 0;
}

struct Context;

s32 rc6_encrypt_unsupported_mp_menu(struct Context *ctx, u32 *out, const u32 *in)
{
    return 9;
}

/* Stores 16 in size_out and returns 0; self is unused. */
s32 cipher_get_block_size_mp_2(void *context, s32 *size)
{
    *size = 16;
    return 0;
}
