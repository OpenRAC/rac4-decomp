/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 net_resolve_saved_address[];
extern void *libc_memcpy(void *, const void *, u32);
// Copies the fixed 48-byte record to the destination.
void *net_resolve_load_address(void *p) {
    return libc_memcpy(p, net_resolve_saved_address, 0x30);
}
