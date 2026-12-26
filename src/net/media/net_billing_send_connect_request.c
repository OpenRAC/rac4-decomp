/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *libc_strncpy(char *, char *, s32);
extern s32 net_get_connection(void);
extern s32 net_get_state(void);
extern s32 net_send_message(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 net_billing_handle_connect_response();
extern s32 D_00169BC0[];
extern s8 D_00169BC8[];
extern s32 D_00169BDC[];
extern s32 net_billing_connect_callback[];
extern s32 net_billing_connect_response_hook[];
extern s32 D_1B7648[];

typedef struct {
    s32 w[0x19];
} Blk;

/* Sends the lobby request 0xDE (names and a 100-byte block) with the given completion callback.
   Returns 0, or -5, -6 or -7 on failure. */
s32 net_billing_send_connect_request(s8 *params, s32 callback, s32 request_value) {
    s8 message[0x1B4];
    s32 st;
    s8 *s3;
    s32 ret;

    if ((D_1B7648[0] == 0) || ((st = net_get_state()) != 1)) {
        return -5;
    }
    if (net_get_connection() == 0) {
        return -6;
    }
    s3 = params + 0x8;
    D_00169BDC[0] = *(s32 *)params;
    libc_strncpy(D_00169BC8, s3, 0x14);
    net_billing_connect_callback[0] = callback;
    net_billing_connect_response_hook[0] = (s32) net_billing_handle_connect_response;
    D_00169BC8[0x13] = 0;
    if (D_00169BC0[0] < 5) {
        if (D_00169BC0[0] > 0) {
            message[4] = st;
            message[5] = st;
            *(s32 *)(message + 0x8) = *(s32 *)params;
            *(s32 *)(message + 0xC) = *(s32 *)(params + 0x4);
            *(s32 *)message = request_value;
            libc_strncpy(message + 0x10, s3, 0x100);
            message[0x10F] = 0;
            libc_strncpy(message + 0x110, params + 0x108, 0x40);
            message[0x14F] = 0;
            *(Blk *)(message + 0x150) = *(Blk *)(params + 0x148);
            ret = -7;
            if (net_send_message(1, 0xDE, 0x1B4, (s32) message) == 0) {
                ret = 0;
            }
            return ret;
        }
    }
    return 0;
}
