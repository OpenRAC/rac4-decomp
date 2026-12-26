/* Call the first resident helper; if its result is negative return 0, otherwise forward that result to the second helper. */
/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 lf_search_module_by_name(void *);
s32 iop_module_stop_unload(s32);

/* Looks up an IOP module by name and stops and unloads it. Returns 0 when it is not found. */
s32 iop_module_unload_by_name(void *name) {
    s32 module_id;

    module_id = lf_search_module_by_name(name);
    if (module_id < 0) {
        return 0;
    }
    return iop_module_stop_unload(module_id);
}
