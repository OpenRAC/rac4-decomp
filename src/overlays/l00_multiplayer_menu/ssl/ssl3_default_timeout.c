/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Return the default session timeout, 7200 seconds. */
s32 ssl3_default_timeout(void) {
    return 7200;
}
