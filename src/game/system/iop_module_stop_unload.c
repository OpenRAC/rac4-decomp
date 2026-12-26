#include "common.h"
#include "names/core.h"
#include "names/game.h"

/* Run the two operations for a valid handle and preserve negative errors. */
s32 lf_stop_module(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 lf_unload_module(s32);
/* Stops and then unloads an IOP module by id. Returns 0 on success, otherwise a negative value. */
s32 iop_module_stop_unload(s32 module_id)
{
    s32 out;
    s32 result = -1;
    if (module_id >= 0) {
        result = lf_stop_module(module_id, 0, 0, &out);
        if (result >= 0) {
            result = lf_unload_module(module_id);
            if (result >= 0)
                result = 0;
        }
    }
    return result;
}
