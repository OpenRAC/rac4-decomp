/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Return the default session timeout, 300 seconds. */
s32 ssl2_default_timeout(void) {
    return 300;
}
