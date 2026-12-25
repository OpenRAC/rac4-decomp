/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 ssl_test_algorithms(s32);                     /* extern */
s32 evp_pkey_copy_parameters(s32, s32);                    /* extern */

/* Copies public-key parameters from one key to another if the algorithm setup call succeeds;
   returns 0 otherwise. */
s32 ssl_copy_key_parameters(s32 to, s32 from) {
    if (ssl_test_algorithms(2) != 0) {
        return evp_pkey_copy_parameters(to, from);
    }
    return 0;
}
