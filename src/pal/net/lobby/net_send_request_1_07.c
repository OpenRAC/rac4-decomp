/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct __attribute__((packed)) Type1 {
    s8 f0[0x66];
} Type1;

typedef struct AccountLoginMessage {
    s32 f0;
    s32 f4;
    s8 f8[0x100];
    s8 f108[0x40];
    s8 f148[0x68];
} AccountLoginMessage;

extern s32 libc_printf(const char *fmt, ...);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern char *libc_strncpy(char *, char *, s32);
extern s32 net_billing_check_ready(void);
extern s32 net_billing_send_connect_request(s8 *arg0, s32 arg1, s32 arg2);
extern s32 net_send_message(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 net_on_billing_login_result();
extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 D_00169D50;
extern s32 D_00169D54;
extern s8 str_idf_medius_account_login_medius_billing[];
extern s8 net_request_number_format[];
extern s8 str_idf_medius_account_login[];
extern s8 str_idf_account_password[];
extern Type1 net_saved_request_1_07;
extern s32 net_reply_1_07_user_data_short;
extern s32 net_reply_1_07_callback_short;

/* Clears four terminator bytes, then sends the 0x66-byte block either through the queued request path
   (copying it to `net_saved_request_1_07` first) or directly with `net_send_message`. */
s32 net_send_request_1_07(Type1 *request, s32 callback, s32 user_data) {
    AccountLoginMessage msg;

    request->f0[0x14] = 0;
    request->f0[0x25] = 0;
    request->f0[0x45] = 0;
    request->f0[0x65] = 0;
    if (net_lobby_state != 1) {
        return -0xF;
    }
    if (D_00169D50 == 1 && net_billing_check_ready() != 0) {
        libc_printf(str_idf_medius_account_login_medius_billing);
        return -0xF;
    }
    if (net_lobby_connection == 0) {
        return -0x10;
    }
    net_reply_1_07_callback_short = callback;
    net_reply_1_07_user_data_short = user_data;
    if (D_00169D50 == 1) {
        msg.f0 = D_00169D54;
        libc_sprintf(msg.f148, net_request_number_format, 0);
        libc_strncpy(msg.f8, &request->f0[0x26], 0x100);
        libc_strncpy(msg.f108, &request->f0[0x46], 0x40);
        libc_printf(str_idf_medius_account_login);
        libc_printf(str_idf_account_password, msg.f8);
        net_saved_request_1_07 = *request;
        return net_billing_send_connect_request((s8 *)&msg, (s32)net_on_billing_login_result, 0) == 0 ? 0 : -5;
    }
    if (net_send_message(1, 7, 0x66, (s32)request) != 0) {
        return -5;
    }
    return 0;
}
