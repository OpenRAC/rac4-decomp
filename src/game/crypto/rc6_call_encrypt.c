/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct Ctx3B0 Ctx3B0;
typedef s32 (*Fn3B0)(Ctx3B0 *, u32 *, const u32 *);
struct Ctx3B0 {
    s32 rounds;
    Fn3B0 encrypt;
    Fn3B0 decrypt;
};

/* Runs the context's encrypt method. */
s32 rc6_call_encrypt(Ctx3B0 *ctx, u32 *out, const u32 *in)
{
    return ctx->encrypt(ctx, out, in);
}
