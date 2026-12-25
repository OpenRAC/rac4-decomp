/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x8];
    s32 size;
    char _pC[0x8];
    s32 (*final)();
};
struct Type1 {
    Type2 *digest;
    char _p4[0x4];
    s32 state_size;
    s32 state;
};

s32 libc_memset(s32, s32, s32);

/* Writes the digest to out and its length through out_len when given, then wipes the digest state. */
void evp_digest_final(Type1 *ctx, s32 out, s32 *out_len) {
    ctx->digest->final(out, ctx->state);
    if (out_len != NULL) {
        *out_len = ctx->digest->size;
    }
    libc_memset(ctx->state, 0, ctx->state_size);
}
