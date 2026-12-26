#include "common.h"
#include "names/game.h"

s32 iop_module_release(s32);                             /* extern */

/* Releases the module whose id the pointer holds; a null pointer counts as success. */
s32 iop_module_release_ref(s32 *module_id) {
    s32 ok;

    ok = 1;
    if (module_id != NULL) {
        ok = iop_module_release(*module_id);
    }
    return ok;
}
