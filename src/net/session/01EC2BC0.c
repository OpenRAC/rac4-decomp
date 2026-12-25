/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Runs func_01EC3240 over slots 0 to 10 of the object, returns 2 when it is NULL. */
extern s32 func_00126880();
extern s32 func_01EC3240(s32 arg0, s32 arg1, s32 *arg2);
extern s32 net_empty_handler(void);

/* For each index from 0 to 10, registers the empty handler with func_00126880 and removes it
   again, adding up the positive counts left; this is probably a count of installed handlers.
   Returns 0, or 2 without an output. */
s32 func_01EC2BC0(s32 total) {
    s32 (*handler)(void);
    s32 result;

    result = 2;
    if (total != 0) {
        handler = net_empty_handler;
        func_01EC3240(0, func_00126880(0, handler, -1), total);
        func_01EC3240(1, func_00126880(1, handler, -1), total);
        func_01EC3240(2, func_00126880(2, handler, -1), total);
        func_01EC3240(3, func_00126880(3, handler, -1), total);
        func_01EC3240(4, func_00126880(4, handler, -1), total);
        func_01EC3240(5, func_00126880(5, handler, -1), total);
        func_01EC3240(6, func_00126880(6, handler, -1), total);
        func_01EC3240(7, func_00126880(7, handler, -1), total);
        func_01EC3240(8, func_00126880(8, handler, -1), total);
        func_01EC3240(9, func_00126880(9, handler, -1), total);
        func_01EC3240(0xA, func_00126880(0xA, handler, -1), total);
        result = 0;
    }
    return result;
}
