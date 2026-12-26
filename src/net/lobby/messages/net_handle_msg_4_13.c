/* cflags: @ee296 -O2 -G0 */
#include "net_request.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s16 D_00169CD8;
/* Handler for message 0x13 of class 4: if a status field is zero and a pending flag is set,
   records that; then either consumes a suppress flag or passes the message to the application's
   callback. Returns the message size, 0x34 bytes. */
s32 net_handle_msg_4_13(s32 arg0, s32 arg1, s32 arg2, u8 *message) {
    if (*(s32 *)(message + 0x18) == 0 && net_request_4_12_resend_record.f10 != 0) {
        D_00169CD8 = 1;
    }
    if (net_request_4_12_resend_record.skip_next_reply == 1) {
        net_request_4_12_resend_record.skip_next_reply = 0;
    } else if (net_request_4_12_callback != NULL) {
        net_request_4_12_callback(message, net_request_4_12_user_data);
    }
    return 0x34;
}
