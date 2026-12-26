/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct DigestContext DigestContext;
typedef struct Type2 Type2;

struct DigestContext {
    char _p0[0x4];
    s32 f4;
    char _p8[0x4];
    u8 *fC;
};

struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
};

s32 evp_md_ctx_set_digest(DigestContext *, s32);
void libc_memcpy(u8 *, u8 *, s32);

/* Copies a digest context: sets the destination to the source digest, then copies its flags word
   and state buffer. Returns 1, or 0 if the digest cannot be set. */
s32 EVP_MD_CTX_copy(DigestContext *dest, Type2 *source) {
    if (!evp_md_ctx_set_digest(dest, source->f0)) return 0;
    dest->f4 = source->f4;
    if (source->fC != 0) {
        libc_memcpy(dest->fC, (u8 *)source->fC, source->f8);
    }
    return 1;
}
