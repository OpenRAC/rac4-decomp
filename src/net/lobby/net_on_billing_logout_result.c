/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_memset(void *, s32, s32);
extern s32 libc_printf(const char *fmt, ...);
extern s32 net_resend_request_1_15(void *);
extern u8 str_idf_billing_logout_callback[];
extern u8 net_saved_request_1_15_short[];
extern s32 net_reply_1_15_user_data;
extern void (*net_reply_1_15_callback)(void *, s32);

/* Callback for the queued path of `net_send_request_1_15`: sends the saved request; when that fails, calls
   the registered callback with a zeroed reply. */
void net_on_billing_logout_result(void) {
    u8 reply[0x1C];

    libc_printf((const char *)str_idf_billing_logout_callback);
    if (net_resend_request_1_15(net_saved_request_1_15_short) != 0) {
        libc_memset(reply, 0, 0x1C);
        *(s32 *)(reply + 0x18) = 0;
        if (net_reply_1_15_callback != 0) {
            net_reply_1_15_callback(reply, net_reply_1_15_user_data);
        }
    }
}
