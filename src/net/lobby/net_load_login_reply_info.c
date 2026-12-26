/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 net_login_reply_info[];
extern void *libc_memcpy(void *, const void *, u32);
// Copies the fixed 24-byte record to the destination.
void *net_load_login_reply_info(void *p) {
    return libc_memcpy(p, net_login_reply_info, 0x18);
}
