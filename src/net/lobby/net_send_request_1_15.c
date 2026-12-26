/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct __attribute__((packed)) Type1 {
    s8 f0[0x26];
} Type1;
extern s32 libc_printf(const char *fmt, ...);
extern s32 net_billing_check_ready(void);
extern s32 net_billing_set_logout_callback();
extern s32 net_send_message();
extern s32 net_on_billing_logout_result();
extern s32 net_lobby_state[];
extern s32 net_lobby_connection[];
extern s32 D_00169D50[];
extern s8 str_idf_medius_account_logout[];
extern s8 str_idf_medius_account_logout_medius_billing[];
extern s8 net_saved_request_1_15_short[];
extern s32 net_reply_1_15_user_data[];
extern s32 net_reply_1_15_callback[];

/* Clears two flag bytes, runs the handshake on the two globals, then copies the 0x26-byte block into `net_saved_request_1_15_short`. */
s32 net_send_request_1_15(Type1 *request, s32 callback, s32 user_data) {
    s32 temp_s0;

    request->f0[0x14] = 0;
    request->f0[0x25] = 0;
    temp_s0 = net_lobby_state[0];
    if (temp_s0 != 1) {
        return -0xF;
    }
    libc_printf(str_idf_medius_account_logout);
    if (D_00169D50[0] == temp_s0 && net_billing_check_ready() != 0) {
        libc_printf(str_idf_medius_account_logout_medius_billing);
        return -0xF;
    }
    if (net_lobby_connection[0] == 0) {
        return -0x10;
    }
    net_reply_1_15_callback[0] = callback;
    net_reply_1_15_user_data[0] = user_data;
    libc_printf(str_idf_medius_account_logout);
    if (D_00169D50[0] == 1) {
        *(Type1 *)net_saved_request_1_15_short = *request;
        if (net_billing_set_logout_callback(net_on_billing_logout_result, 0) == 0) {
            return (net_send_message(1, 0x15, 0x26, request) == 0) ? 0 : -5;
        }
        return -3;
    }
    return (net_send_message(1, 0x15, 0x26, request) == 0) ? 0 : -5;
}
