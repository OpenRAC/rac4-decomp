/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 request_id; s32 status; s8 version_major; s8 version_minor; char _pA[6]; u32 f10; s16 text_length; char text[1]; } Msg;
typedef void (*Cb)(s32, u32 *, s32);
extern char net_billing_service_version[];
extern char str_medius_billing_service_version[];
extern char D_00169BC8[];
extern s32 net_billing_state;
extern Cb net_billing_connect_callback;
extern s32 libc_sprintf(char *, const char *, ...);
extern char *libc_strncpy(char *, const char *, s32);
/* Response handler for the connect request: logs it, copies the returned string, marks the state
   when the status is 2 or 3, and calls the stored callback. */
void net_billing_handle_connect_response(s32 a, s32 b, s32 c, Msg *message) {
    u32 x;
    s32 status;
    s32 request_id = message->request_id;
    libc_sprintf(net_billing_service_version, str_medius_billing_service_version, message->version_major, message->version_minor);
    libc_strncpy(D_00169BC8, message->text, message->text_length);
    status = message->status;
    if (status == 0) {
        x = message->f10;
        if (x < 4) {
            if (x >= 2) {
                net_billing_state = 2;
            }
        }
    } else {
        x = 0;
    }
    if (net_billing_connect_callback != 0) {
        net_billing_connect_callback(status, &x, request_id);
    }
}
