/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

/* Runs `net_memcheck_count_intc_handler` over slots 0 to 10 of the object, returns 2 when it is NULL. */
extern s32 add_intc_handler();
extern s32 net_memcheck_count_intc_handler(s32 arg0, s32 arg1, s32 *arg2);
extern s32 net_empty_handler(void);

/* For each index from 0 to 10, registers the empty handler with `add_intc_handler` and removes it
   again, adding up the positive counts left; this is probably a count of installed handlers.
   Returns 0, or 2 without an output. */
s32 net_count_intc_handlers(s32 total) {
    s32 (*handler)(void);
    s32 result;

    result = 2;
    if (total != 0) {
        handler = net_empty_handler;
        net_memcheck_count_intc_handler(0, add_intc_handler(0, handler, -1), total);
        net_memcheck_count_intc_handler(1, add_intc_handler(1, handler, -1), total);
        net_memcheck_count_intc_handler(2, add_intc_handler(2, handler, -1), total);
        net_memcheck_count_intc_handler(3, add_intc_handler(3, handler, -1), total);
        net_memcheck_count_intc_handler(4, add_intc_handler(4, handler, -1), total);
        net_memcheck_count_intc_handler(5, add_intc_handler(5, handler, -1), total);
        net_memcheck_count_intc_handler(6, add_intc_handler(6, handler, -1), total);
        net_memcheck_count_intc_handler(7, add_intc_handler(7, handler, -1), total);
        net_memcheck_count_intc_handler(8, add_intc_handler(8, handler, -1), total);
        net_memcheck_count_intc_handler(9, add_intc_handler(9, handler, -1), total);
        net_memcheck_count_intc_handler(0xA, add_intc_handler(0xA, handler, -1), total);
        result = 0;
    }
    return result;
}
