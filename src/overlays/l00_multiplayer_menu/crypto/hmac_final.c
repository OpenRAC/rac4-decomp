/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_00540E58(s32 arg0);
extern void evp_digest_update(s32 arg0, s32 arg1, u32 arg2);
extern void evp_digest_final(s32 arg0, s32 arg1, s32 *arg2);
extern s32 EVP_MD_CTX_copy(s32 arg0, s32 arg1);

/* Finishes the inner digest, hashes it with the outer context and writes the MAC and its length.
   Returns 1 on success. */
s32 hmac_final(s32 *ctx, s32 out, s32 out_len) {
    s32 inner[8];
    s32 inner_len;

    func_00540E58(ctx[0]);
    evp_digest_final(ctx[1], inner, &inner_len);
    if (EVP_MD_CTX_copy(ctx[1], ctx[3]) == 0) {
        return 0;
    }
    evp_digest_update(ctx[1], inner, inner_len);
    evp_digest_final(ctx[1], out, out_len);
    return 1;
}
