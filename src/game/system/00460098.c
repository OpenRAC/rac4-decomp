#include "common.h"

s32 func_00460020(s32);                             /* extern */

/* Releases the module whose id the pointer holds; a null pointer counts as success. */
s32 func_00460098(s32 *module_id) {
    s32 ok;

    ok = 1;
    if (module_id != NULL) {
        ok = func_00460020(*module_id);
    }
    return ok;
}
