/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct DigestContext DigestContext;
typedef struct DigestMethod DigestMethod;
struct DigestMethod {
    char _p0[0x8];
    s32 size;
    char _pC[0x8];
    s32 (*final)();
};
struct DigestContext {
    DigestMethod *digest;
    char _p4[0x4];
    s32 state_size;
    s32 state;
};

s32 libc_memset(s32, s32, s32);

/* Writes the digest to out and its length through out_len when given, then wipes the digest state. */
void evp_digest_final(DigestContext *ctx, s32 out, s32 *out_len) {
    ctx->digest->final(out, ctx->state);
    if (out_len != NULL) {
        *out_len = ctx->digest->size;
    }
    libc_memset(ctx->state, 0, ctx->state_size);
}
