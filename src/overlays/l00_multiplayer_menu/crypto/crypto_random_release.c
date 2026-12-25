/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 crypto_random_cleanup(s32);
s32 func_L00_00520E90();

/* Runs cleanup on the shared random generator and returns 0. */
s32 crypto_random_release(void) {
    crypto_random_cleanup(func_L00_00520E90());
    return 0;
}
