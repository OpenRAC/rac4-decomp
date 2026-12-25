/* cflags: @ee296 -O2 -G0 */
#include "common.h"
extern s32 func_001268A0(int n, int id);

/* Removes the handler with func_001268A0 when the id is valid and adds a positive return value
   to the total. Returns 0. */
s32 func_01EC3240(s32 index, s32 handler_id, s32 *total) {
    s32 remaining;

    if (handler_id >= 0) {
        remaining = func_001268A0(index, handler_id);
        if (remaining > 0) {
            *total += remaining;
        }
    }
    return 0;
}
