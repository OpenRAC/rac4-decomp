/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_00520DC8(s32, s32, s32);
extern void *crypto_random_get_method(void);

/* Asks the shared random generator for length bytes in out, stores the result through status and
   returns 0. */
s32 crypto_random_fill(s32 unused0, s32 length, s32 out, s32 *status) {
    (void)unused0;
    *status = func_00520DC8(crypto_random_get_method(), out, length);
    return 0;
}
