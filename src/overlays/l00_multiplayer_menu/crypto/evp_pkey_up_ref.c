/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 crypto_add_lock(void *, s32, s32, void *, s32);
extern u8 str_p_lib_c[];

/* Add a reference to key under the key reference lock. */
void evp_pkey_up_ref(s32 *key) {
    crypto_add_lock(key + 2, 1, 10, str_p_lib_c, 0xAE);
}
