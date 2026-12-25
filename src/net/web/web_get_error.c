/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

/* Returns the recorded network error code, or 0. */
s32 web_get_error(void) {
    return (*(s32 *)(0x21D9B0));
}
