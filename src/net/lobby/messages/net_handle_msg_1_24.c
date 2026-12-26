#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 (*net_reply_1_f3_callback[])(s32, s32);
extern s32 net_reply_1_f3_user_data[];

/* Loads the optional net callback, calls it with the fourth argument and the word at `net_reply_1_f3_user_data`, and returns 0xBC (188). */
s32 net_handle_msg_1_24(s32 param1, s32 param2, s32 param3, s32 param4) {
    if (net_reply_1_f3_callback[0] != 0) {
        net_reply_1_f3_callback[0](param4, net_reply_1_f3_user_data[0]);
    }
    return 0xBC;
}
