/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
extern s32 remove_intc_handler(int n, int id);

/* Removes the handler with `remove_intc_handler` when the id is valid and adds a positive return value
   to the total. Returns 0. */
s32 net_memcheck_count_intc_handler(s32 index, s32 handler_id, s32 *total) {
    s32 remaining;

    if (handler_id >= 0) {
        remaining = remove_intc_handler(index, handler_id);
        if (remaining > 0) {
            *total += remaining;
        }
    }
    return 0;
}
