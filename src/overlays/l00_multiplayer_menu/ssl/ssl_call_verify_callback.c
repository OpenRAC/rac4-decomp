#include "common.h"
#include "names/levels.h"

// Call arg2(arg0, pair[1], pair[0]) when callback is set, else return 0.

/* Calls callback with arg0 and the two words of pair in reverse order, or returns 0 if there is
   no callback. */
s32 ssl_call_verify_callback(s32 arg0, s32 *pair, s32 (*callback)(s32, s32, s32)) {
    s32 ret = 0;

    if (callback != 0) {
        ret = callback(arg0, pair[1], pair[0]);
    }
    return ret;
}
