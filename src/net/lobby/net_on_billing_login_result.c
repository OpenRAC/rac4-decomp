/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_idf_billing_login_callback[];
extern char str_idf[];
extern char str_idf_billing_token_status[];
extern char str_mbill_failure[];
extern char str_mbill_rejected[];
extern char str_mbill_posted[];
extern char str_mbill_bumped[];
extern char str_mbill_inuse[];
extern char str_mbill_invalid_title[];
extern char str_mbill_invalid_account[];
extern char str_mbill_invalid_password[];
extern char str_mbill_invalid_purcahse[];
extern char str_mbill_invalid_product[];
extern char str_mbill_token_timeout[];
extern char str_mbill_default[];
extern u8 net_saved_request_1_07[];
extern void (*net_reply_1_07_callback)(void *, s32);
extern s32 net_reply_1_07_user_data;

extern s32 libc_printf(const char *, ...);
extern void net_billing_get_library_version(char *, s32);
extern void net_billing_get_service_version(char *, s32);
extern s32 net_resend_request_1_07(void *);
extern s32 libc_memset(void *, s32, s32);

/* Callback for the queued path of `net_send_request_1_07`: logs the result status, resends the saved
   request on status 2 or 3, and otherwise (or when the resend fails) calls the registered
   callback with a zeroed reply holding a negative error code at +0x18. */
void net_on_billing_login_result(void *arg0, s32 *status) {
    char buf[0x40];
    u8 reply[0xC4];
    s32 error_code = -0x3E3;
    s32 resend;

    (void)arg0;
    libc_printf(str_idf_billing_login_callback);
    net_billing_get_library_version(buf, 0x40);
    libc_printf(str_idf, buf);
    net_billing_get_service_version(buf, 0x40);
    libc_printf(str_idf, buf);
    libc_printf(str_idf_billing_token_status, *status);

    switch (*status) {
    case 0:
        libc_printf(str_mbill_failure);
        resend = 0;
        break;
    case 1:
        libc_printf(str_mbill_rejected);
        resend = 0;
        break;
    case 2:
        libc_printf(str_mbill_posted);
        resend = 1;
        break;
    case 3:
        libc_printf(str_mbill_bumped);
        resend = 1;
        break;
    case 4:
        error_code = -0x3E5;
        libc_printf(str_mbill_inuse);
        resend = 0;
        break;
    case 5:
        error_code = -0x3BA;
        libc_printf(str_mbill_invalid_title);
        resend = 0;
        break;
    case 6:
        error_code = -0x3E6;
        libc_printf(str_mbill_invalid_account);
        resend = 0;
        break;
    case 7:
        error_code = -0x3D2;
        libc_printf(str_mbill_invalid_password);
        resend = 0;
        break;
    case 8:
        libc_printf(str_mbill_invalid_purcahse);
        resend = 0;
        break;
    case 9:
        libc_printf(str_mbill_invalid_product);
        resend = 0;
        break;
    case 10:
        libc_printf(str_mbill_token_timeout);
        resend = 0;
        break;
    default:
        libc_printf(str_mbill_default);
        resend = 0;
        break;
    }

    if (!resend || net_resend_request_1_07(net_saved_request_1_07) != 0) {
        libc_memset(reply, 0, 0xC4);
        *(s32 *)(reply + 0x18) = error_code;
        if (net_reply_1_07_callback != 0) {
            net_reply_1_07_callback(reply, net_reply_1_07_user_data);
        }
    }
}
