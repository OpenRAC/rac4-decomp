#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_reply_1_25_callback[])(s32, s32);
extern s32 net_reply_1_25_user_data[];

/* Calls the global net handler in `net_reply_1_25_callback` with the 4th incoming arg plus the word in `net_reply_1_25_user_data`, returns 0xB8. */
s32 net_on_reply_1_25(s32 a, s32 b, s32 c, s32 reply) {
    if (net_reply_1_25_callback[0] != 0) {
        net_reply_1_25_callback[0](reply, net_reply_1_25_user_data[0]);
    }
    return 0xB8;
}
