/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 crypto_random_mix(void *arg0, s32 arg1, s32 arg2);
extern void *crypto_random_get_method(void);

// Forwards two fields of the argument to `crypto_random_mix` and returns 0.
s32 crypto_random_seed(s32 arg0, s32 *arg1) {
    crypto_random_mix(crypto_random_get_method(), arg1[1], arg1[0]);
    return 0;
}
