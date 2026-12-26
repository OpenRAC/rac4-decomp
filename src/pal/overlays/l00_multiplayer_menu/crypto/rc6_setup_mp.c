/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Rc6Context Rc6Context;
typedef s32 (*Transform)(Rc6Context *, u32 *, const u32 *);
struct Rc6Context {
    s32 rounds;
    Transform encrypt;
    Transform decrypt;
};

typedef struct {
    const u8 *data;
    s32 size;
} Key;

typedef s32 (*Setup)(Rc6Context *, const Key *, s32);
extern s32 rc6_encrypt_block_pal(Rc6Context *, u32 *, const u32 *);
extern s32 rc6_call_encrypt(Rc6Context *, u32 *, const u32 *);
extern s32 func_L00_0055E768(Rc6Context *, const Key *, s32);
extern s32 func_L00_0055E9A0(Rc6Context *, const Key *, s32);
extern s32 func_L00_0055F500(Rc6Context *, const Key *, s32);
extern s32 func_L00_00560088(Rc6Context *, const Key *, s32);

/* Set the transform callbacks and select setup by key length. */
s32 rc6_setup_mp(Rc6Context *ctx, const Key *key, const s32 *rounds)
{
    Setup setup = func_L00_0055E768;
    s32 bits = key->size * 8;

    s32 count = *rounds;

    ctx->rounds = count;
    if (count == 20) {
        ctx->encrypt = rc6_encrypt_block_pal;
        ctx->decrypt = rc6_call_encrypt;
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
