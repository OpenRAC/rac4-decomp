#include "common.h"
#include "names/core.h"
#include "names/game.h"

/* Queries and closes a valid handle, reporting failure from either operation. */
extern s32 lf_stop_module(s32, s32, const void *, s32 *);
extern s32 lf_unload_module(s32);
/* Stops and unloads the IOP module with the given id. Returns 0 if either step fails; a negative
   id counts as success. */
s32 iop_module_release(s32 module_id)
{
    s32 out = 0, result = 1;
    if (module_id >= 0) {
        if (lf_stop_module(module_id, 0, 0, &out) < 0)
            result = 0;
        else if (lf_unload_module(module_id) < 0)
            result = 0;
    }
    return result;
}
