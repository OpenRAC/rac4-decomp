/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 crypto_free();

/* Calls `crypto_free`, the library release routine, with whatever argument it was given. */
void crypto_free_level(void) {
    crypto_free();
}
