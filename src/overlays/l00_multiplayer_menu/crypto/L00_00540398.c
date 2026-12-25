/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void crypto_free(void *);

/* Passes its argument on to `crypto_free`. */
void func_L00_00540398(void *block) {
    crypto_free(block);
}
