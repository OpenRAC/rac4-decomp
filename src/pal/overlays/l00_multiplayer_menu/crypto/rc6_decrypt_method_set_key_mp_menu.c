/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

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
extern s32 func_L00_0055DEF8(Context *, u32 *, const u32 *);
extern s32 func_L00_0055E768(Context *, const Key *, s32);
extern s32 func_L00_0055E9A0(Context *, const Key *, s32);
extern s32 func_L00_0055F500(Context *, const Key *, s32);
extern s32 func_L00_00560088(Context *, const Key *, s32);

/* Set the transform callbacks and select setup by key length. */
s32 rc6_decrypt_method_set_key_mp_menu(Context *ctx, const Key *key, const s32 *rounds)
{
    Setup setup = func_L00_0055E768;
    s32 bits = key->size * 8;

    s32 count = *rounds;

    ctx->rounds = count;
    if (count == 20) {
        ctx->encrypt = rc6_encrypt_unsupported_mp_menu;
        ctx->decrypt = func_L00_0055DEF8;
    } else {
        return 9;
    }
    switch (bits) {
    case 128:
        setup = func_L00_0055E9A0;
        break;
    case 192:
        setup = func_L00_0055F500;
        break;
    case 256:
        setup = func_L00_00560088;
        break;
    }
    return setup(ctx, key, count);
}
