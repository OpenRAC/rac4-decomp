/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_0051B4A8();
void crypto_random_control(void *, s32, void *);
extern s32 crypto_random_default_state[];
extern s32 crypto_random_default_generator[];

/* One-time init of the `crypto_random_default_state` block, returns `crypto_random_default_generator`. */
s32 *crypto_random_default(void) {
    s32 buf[4];
    if (!(crypto_random_default_state[12] & 2)) {
        buf[0] = 2;
        crypto_random_default_state[12] |= 2;
        crypto_random_default_state[6] = (s32)crypto_random_default_state;
        crypto_random_default_state[8] = func_0051B4A8();
        crypto_random_default_state[9] = 0;
        crypto_random_control(crypto_random_default_generator, 0x10, buf);
    }
    return crypto_random_default_generator;
}
