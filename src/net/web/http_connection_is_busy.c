/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
/* Returns 1 unless `http_connection_get_state` gives 0 or 2, in which case it returns 0. */
s32 http_connection_get_state();

s32 http_connection_is_busy(void) {
    s32 temp = http_connection_get_state();

    if (temp == 0 || temp == 2) {
        return 0;
    }
    return 1;
}
