/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"

extern void func_01EA91C0(u8 *, u32);
// Formats the first word into the supplied buffer and returns zero.
s32 func_01EB4E40(u8 *buffer, NetAddressWords value) {
    func_01EA91C0(buffer, value.f0);
    return 0;
}
