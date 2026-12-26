/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 alg_call_init_if_unset(void *arg0, s32 (**arg1)(void *, s32), s32 arg2);
extern char crypto_bytes_param_methods[];

/* Stores the address of the table `crypto_bytes_param_methods` in *arg0 and returns 1.
 * Parameter arg0 receives the table. */
s32 crypto_get_bytes_param_methods(void **out) {
    *out = crypto_bytes_param_methods;
    return 1;
}
