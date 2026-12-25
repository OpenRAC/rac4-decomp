#include "common.h"
#include "names/levels.h"

// Call method +0x10 with (+0xC, arg1, arg2 widened to 64 bits).

typedef struct Type2 {
    char _p0[0x10];
    void (*update)(s32 arg0, s32 arg1, u64 arg2);
} Type2;

typedef struct Type1 {
    Type2 *digest;
    char _p4[0xC - 0x4];
    s32 state;
} Type1;

/* Feeds len bytes of data to the digest through its method's update function. */
void evp_digest_update(Type1 *ctx, s32 data, u32 len) {
    ctx->digest->update(ctx->state, data, len);
}
