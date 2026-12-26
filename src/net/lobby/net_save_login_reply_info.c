/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 net_login_reply_info[];
extern void *libc_memcpy(void *, const void *, u32);
// Copies the source record to the fixed destination.
void *net_save_login_reply_info(const void *p) {
    return libc_memcpy(net_login_reply_info, p, 0x18);
}
