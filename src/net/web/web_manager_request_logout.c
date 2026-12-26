/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

/* Sets the flag at 0x20. */
void web_manager_request_logout(u8 *object) {
    *(s32*)(object + 0x20) = 1;
}
