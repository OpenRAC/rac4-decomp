/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void crypto_free(void *);

/* Passes its argument on to `crypto_free`. */
void evp_encode_ctx_free(void *block) {
    crypto_free(block);
}
