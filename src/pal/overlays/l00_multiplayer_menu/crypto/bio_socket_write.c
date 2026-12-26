/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

extern s32 *net_errno_ptr_forward(void);
extern s64 net_socket_send_call_mp(s32 handle, const void *data, u32 count, u32 flags);
extern void bio_reset_retry_flags(PalConnectionRequest *request);
extern s32 bio_socket_should_retry(s32 result);

/* Sends bytes from `src` through the BIO socket and sets the write retry flags when needed.
   Returns the send result. */
s32 bio_socket_write(PalConnectionRequest *request, const void *data, u32 count)
{
    s32 result;

    *net_errno_ptr_forward() = 0;
    result = net_socket_send_call_mp(*(s32 *)((u8 *)request + 0x1C), data, count, 0);
    bio_reset_retry_flags(request);
    if (result <= 0 && bio_socket_should_retry(result)) {
        bio_set_retry_write(request);
    }
    return result;
}
