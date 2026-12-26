/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Context Context;
typedef s32 (*Transform)(Context *, u32 *, const u32 *);
struct Context {
    s32 rounds;
    Transform encrypt;
    Transform decrypt;
};

typedef struct {
    const u8 *data;
    s32 size;
} Key;

typedef s32 (*Setup)(Context *, const Key *, s32);
extern s32 rc6_encrypt_unsupported_mp_menu(Context *, u32 *, const u32 *);
extern s32 func_L00_0055D9F8(Context *, u32 *, const u32 *);
extern s32 func_L00_0055E268(Context *, const Key *, s32);
extern s32 func_L00_0055E4A0(Context *, const Key *, s32);
extern s32 func_L00_0055F000(Context *, const Key *, s32);
extern s32 func_L00_0055FB88(Context *, const Key *, s32);

/* Set the transform callbacks and select setup by key length. */
s32 rc6_decrypt_method_set_key_mp_menu(Context *ctx, const Key *key, const s32 *rounds)
{
    Setup setup = func_L00_0055E268;
    s32 bits = key->size * 8;

    s32 count = *rounds;

    ctx->rounds = count;
    if (count == 20) {
        ctx->encrypt = rc6_encrypt_unsupported_mp_menu;
        ctx->decrypt = func_L00_0055D9F8;
    } else {
        return 9;
    }
    switch (bits) {
    case 128:
        setup = func_L00_0055E4A0;
        break;
    case 192:
        setup = func_L00_0055F000;
        break;
    case 256:
        setup = func_L00_0055FB88;
        break;
    }
    return setup(ctx, key, count);
}
