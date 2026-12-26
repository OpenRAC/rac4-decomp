#include "common.h"
#include "names/levels.h"

void ssl_dispatch_cert_cleanup();                              /* extern */
void ssl_clear_algorithm_flags();                              /* extern */
void err_free_strings();                              /* extern */
void err_remove_state();                             /* extern */
void evp_cleanup();                              /* extern */
void obj_name_cleanup();                             /* extern */
void obj_cleanup();                              /* extern */
void crypto_random_cleanup(s32);                           /* extern */
s32 crypto_random_get_method();                            /* extern */

/* Releases the library's registered methods, name tables, error state and algorithm flags.
   Returns 1. */
s32 ssl_library_cleanup(void) {
    evp_cleanup();
    crypto_random_cleanup(crypto_random_get_method());
    obj_name_cleanup(-1);
    obj_cleanup();
    ssl_dispatch_cert_cleanup();
    ssl_clear_algorithm_flags();
    err_remove_state(0);
    err_free_strings();
    return 1;
}
