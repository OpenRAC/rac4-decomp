/* Call the first resident helper; if its result is negative return 0, otherwise forward that result to the second helper. */
/* cflags: @ee29 -O2 -G8 */
#include "common.h"

extern s32 func_0012CB20(void *);
s32 func_0045F410(s32);

/* Looks up an IOP module by name and stops and unloads it. Returns 0 when it is not found. */
s32 func_0045F460(void *name) {
    s32 module_id;

    module_id = func_0012CB20(name);
    if (module_id < 0) {
        return 0;
    }
    return func_0045F410(module_id);
}
