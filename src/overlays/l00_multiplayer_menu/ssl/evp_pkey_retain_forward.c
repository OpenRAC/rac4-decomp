/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void evp_pkey_up_ref(s32 *);

/* Passes its argument on to `evp_pkey_up_ref`. */
void evp_pkey_retain_forward(s32 *key) {
    evp_pkey_up_ref(key);
}
