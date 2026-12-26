/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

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
extern s32 rc6_reject_encrypt(Context *, u32 *, const u32 *);
extern s32 rc6_decrypt_block(Context *, u32 *, const u32 *);
extern s32 rc6_set_key(Context *, const Key *, s32);
extern s32 rc6_set_key_128(Context *, const Key *, s32);
extern s32 rc6_set_key_192(Context *, const Key *, s32);
extern s32 rc6_set_key_256(Context *, const Key *, s32);

/* Set the transform callbacks and select setup by key length. */
s32 rc6_decrypt_method_set_key(Context *ctx, const Key *key, const s32 *rounds)
{
    Setup setup = rc6_set_key;
    s32 bits = key->size * 8;
    s32 count = *rounds;

    ctx->rounds = count;
    if (count == 20) {
        ctx->encrypt = rc6_reject_encrypt;
        ctx->decrypt = rc6_decrypt_block;
    } else {
        return 9;
    }
    switch (bits) {
    case 128:
        setup = rc6_set_key_128;
        break;
    case 192:
        setup = rc6_set_key_192;
        break;
    case 256:
        setup = rc6_set_key_256;
        break;
    }
    return setup(ctx, key, count);
}
