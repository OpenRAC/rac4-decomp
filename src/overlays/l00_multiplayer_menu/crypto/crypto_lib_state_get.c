/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 crypto_lib_state[];

/* Returns the crypto library's shared state. */
u8 * crypto_lib_state_get(void) {
    return crypto_lib_state;
}
