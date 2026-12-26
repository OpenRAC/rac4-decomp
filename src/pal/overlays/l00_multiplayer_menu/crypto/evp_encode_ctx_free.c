/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern void crypto_free(void *);

void evp_encode_ctx_free(void *memory)
{
    crypto_free(memory);
}
