/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 ERR_put_error(s32, s32, s32, s32, s32); /* extern */
void *crypto_lib_state_get();                          /* extern */

/* Returns the signature size from the installed DSA method, or -1 with an error if there is
   none. */
s32 dsa_method_size(s32 dsa) {
    s32 (*size_fn)(s32);

    size_fn = (*(s32 (**)(s32))((u8 *)(crypto_lib_state_get()) + 0x28));
    if (size_fn == NULL) {
        ERR_put_error(0xA, 0x6B, 0xE, 0, 0);
        return -1;
    }
    return size_fn(dsa);
}
