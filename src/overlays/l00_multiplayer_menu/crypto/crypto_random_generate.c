/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 key[0x18];
    u8 *key2;
    s32 counter;
    s32 hash;
    s32 ctx;
} RandomState;

s32 func_0051A6E0(s32);
void evp_digest_init(s32, s32);
void evp_digest_update(s32, void *, s32);
void evp_digest_final(s32, u8 *, s32 *);
s32 evp_md_ctx_new(void);
void evp_md_ctx_free(s32);
s32 crypto_random_add(void *arg0, void *arg1, s32 arg2);

/* Fills out with num pseudo-random bytes by hashing the two state halves and a counter block by
   block, re-keying the state after each block. Returns num, or 0 if no digest context can be
   made. */
s32 crypto_random_generate(void *generator, u8 *out, s32 num) {
    u8 buf[0x20];
    s32 len;
    RandomState *state;
    s32 md_ctx;
    s32 digest_size;
    s32 n;
    s32 i;
    s32 a;
    s32 b;
    s32 more;

    state = *(RandomState **)((u8 *)generator + 0xC);
    md_ctx = state->ctx;
    if (md_ctx == 0) {
        md_ctx = evp_md_ctx_new();
        if (md_ctx == 0) {
            return 0;
        }
    }
    crypto_random_add(generator, out, num);
    n = 0;
    more = n < num;
    digest_size = func_0051A6E0(state->hash);
    while (more) {
        evp_digest_init(md_ctx, state->hash);
        evp_digest_update(md_ctx, state, 0x18);
        evp_digest_update(md_ctx, state->key2, 0x18);
        evp_digest_update(md_ctx, &state->counter, 4);
        state->counter++;
        evp_digest_final(md_ctx, buf, &len);
        for (i = digest_size; more && i != 0;) {
            i--;
            out[n] = buf[i];
            n++;
            more = n < num;
        }
        evp_digest_init(md_ctx, state->hash);
        evp_digest_update(md_ctx, state, 0x18);
        evp_digest_update(md_ctx, state->key2, 0x18);
        evp_digest_update(md_ctx, &state->counter, 4);
        evp_digest_update(md_ctx, buf, digest_size);
        evp_digest_final(md_ctx, buf, &len);
        a = (u32)(state->counter * (digest_size / 2)) % 24;
        b = (a + digest_size / 2) % 24;
        for (i = 0; i < digest_size / 2; i++) {
            state->key[(a + i) % 24] ^= buf[i];
            state->key2[(b + i) % 24] ^= buf[i + digest_size / 2];
        }
    }
    if (state->ctx == 0) {
        evp_md_ctx_free(md_ctx);
    }
    return num;
}
