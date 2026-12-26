#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_0c_callback[])(s32, s32);
extern s32 net_msg_1_0c_context[];

/* Calls the optional net callback at 0x1BCA58 with the 4th argument and the global at 0x1BC860, then returns 0x1CC. */
s32 net_handle_msg_1_0c(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    if (net_msg_1_0c_callback[0] != 0) {
        net_msg_1_0c_callback[0](reply, net_msg_1_0c_context[0]);
    }
    return 0x1CC;
}
