/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 ssl_test_algorithms(s32);                     /* extern */
s32 evp_pkey_size(s32 *);                       /* extern */

/* Returns the size of a public key from the key library, or 0 for a null key or a type 0x74 key
   when the algorithm setup call reports nothing. */
s32 ssl_key_size(s32 *pkey) {
    if (pkey != NULL) {
        if ((*pkey != 0x74) || (ssl_test_algorithms(2) != 0)) {
            return evp_pkey_size(pkey);
        }
        /* Duplicate return node #5. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
