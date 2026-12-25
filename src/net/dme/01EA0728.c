/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"

/* Writes the default address as text into the buffer. Returns 0, or 0x17 for null. */
s32 func_01EA0728(void *buffer) {
    NetConfiguredAddressValue address;
    if (buffer == NULL) {
        return 0x17;
    }
    dme_default_address(&address);
    func_01EA8C38(buffer, address.words);
    return 0;
}
