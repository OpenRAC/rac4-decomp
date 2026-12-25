/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 libc_printf(const char *, ...);
s32 net_send_message(s32, s32, s32, void *);
extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 D_001984F8[];
extern s32 D_001B78E0[];

/* Sends the saved class 1, type 0x15 request again. Returns 0, -15, -16 or -5. */
s32 net_resend_request_1_15(void) {
    libc_printf((const char *)D_001984F8);
    if (net_lobby_state != 1) return -0xF;
    if (net_lobby_connection == 0) return -0x10;
    return (net_send_message(1, 0x15, 0x26, D_001B78E0) == 0) ? 0 : -5;
}
