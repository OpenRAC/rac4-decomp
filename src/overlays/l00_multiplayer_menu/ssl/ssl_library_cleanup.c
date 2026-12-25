#include "common.h"
#include "names/levels.h"

void ssl_dispatch_cert_cleanup();                              /* extern */
void ssl_clear_algorithm_flags();                              /* extern */
void err_free_strings();                              /* extern */
void func_L00_0051A080();                             /* extern */
void func_L00_0051A990();                              /* extern */
void func_L00_0051C498();                             /* extern */
void obj_cleanup();                              /* extern */
void crypto_random_cleanup(s32);                           /* extern */
s32 func_L00_00520E90();                            /* extern */

/* Releases the library's registered methods, name tables, error state and algorithm flags.
   Returns 1. */
s32 ssl_library_cleanup(void) {
    func_L00_0051A990();
    crypto_random_cleanup(func_L00_00520E90());
    func_L00_0051C498(-1);
    obj_cleanup();
    ssl_dispatch_cert_cleanup();
    ssl_clear_algorithm_flags();
    func_L00_0051A080(0);
    err_free_strings();
    return 1;
}
