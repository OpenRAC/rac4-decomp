/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004F9158 (src/levels/39_multiplayer_menu/L39_004F8A78.c, GPL-3.0), the same code in both games. */

extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern void *evp_md_ctx_new(void);
extern s32 func_L00_00519490(void *, s32);
extern void evp_digest_update(void *, void *, s32);
extern void evp_digest_final(void *, s32, s32);
extern void func_L00_0051A7B8(void *);
/* Encodes an object with `i2d` into a temporary buffer, then digests it and finishes into the
   given output. Returns 1 when the digest started, else 0. */
s32 asn1_i2d_to_stream(s32 (*i2d)(s32, void **), s32 digest, s32 object, s32 output, s32 output_length) {
    void *context;
    void *buffer;
    s32 size;
    s32 ret;
    void *cursor;
    ret = 0;
    buffer = 0;
    context = evp_md_ctx_new();
    if (context != 0) {
        size = i2d(object, 0);
        if (size > 0) {
            buffer = crypto_malloc(size);
            if (buffer == 0) {
                goto close;
            }
        }
        cursor = buffer;
        i2d(object, &cursor);
        if (func_L00_00519490(context, digest) != 0) {
            ret = 1;
            evp_digest_update(context, buffer, size);
            evp_digest_final(context, output, output_length);
        }
    }
    if (buffer != 0) {
        crypto_free(buffer);
    }
close:
    if (context != 0) {
        func_L00_0051A7B8(context);
    }
    return ret;
}
