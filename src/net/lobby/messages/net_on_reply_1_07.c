/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"
extern void net_save_login_reply_info(void *);
extern s32 net_reply_1_07_user_data_short[];
extern s32 net_reply_1_07_callback_short[];

/* Calls `net_save_login_reply_info` on the sub-object at +0x44 when the word at +0x18 is zero, then the optional handler `net_reply_1_07_callback_short`; returns 0xC4. */
s32 net_on_reply_1_07(s32 arg0, s32 arg1, s32 arg2, void *reply) {
    u8 *sub;

    sub = (u8 *)reply + 0x44;
    if (*(s32 *)((u8 *)reply + 0x18) == 0) {
        net_save_login_reply_info(sub);
    }
    if (net_reply_1_07_callback_short[0] != 0) {
        ((void (*)(void *, s32))net_reply_1_07_callback_short[0])(reply, net_reply_1_07_user_data_short[0]);
    }
    return 0xC4;
}
