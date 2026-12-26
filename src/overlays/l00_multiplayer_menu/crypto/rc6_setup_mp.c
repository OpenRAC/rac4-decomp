/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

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
extern s32 rc6_encrypt_block(Rc6Context *, u32 *, const u32 *);
extern s32 rc6_call_encrypt(Rc6Context *, u32 *, const u32 *);
extern s32 rc6_set_key(Rc6Context *, const Key *, s32);
extern s32 rc6_set_key_128(Rc6Context *, const Key *, s32);
extern s32 rc6_set_key_192(Rc6Context *, const Key *, s32);
extern s32 rc6_set_key_256(Rc6Context *, const Key *, s32);

/* Sets up an RC6 context: records the round count (only 20 is accepted, otherwise returns 9),
   installs the encrypt and decrypt routines and runs the key schedule for the key size of 128,
   192 or 256 bits. */
s32 rc6_setup_mp(Rc6Context *ctx, const Key *key, const s32 *rounds)
{
    Setup setup = rc6_set_key;
    s32 bits = key->size * 8;
    s32 count = *rounds;

    ctx->rounds = count;
    if (count == 20) {
        ctx->encrypt = rc6_encrypt_block;
        ctx->decrypt = rc6_call_encrypt;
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
