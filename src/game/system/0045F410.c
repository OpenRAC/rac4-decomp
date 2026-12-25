#include "common.h"

/* Run the two operations for a valid handle and preserve negative errors. */
s32 func_0012C888(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 func_0012CA90(s32);
/* Stops and then unloads an IOP module by id. Returns 0 on success, otherwise a negative value. */
s32 func_0045F410(s32 module_id)
{
    s32 out;
    s32 result = -1;
    if (module_id >= 0) {
        result = func_0012C888(module_id, 0, 0, &out);
        if (result >= 0) {
            result = func_0012CA90(module_id);
            if (result >= 0)
                result = 0;
        }
    }
    return result;
}
