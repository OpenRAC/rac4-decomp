#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_4_06_callback[])(s32, s32);
extern s32 net_msg_4_06_context[];

// Calls the installed network callback (if any) with the 4th argument and a stored word, then returns 64.
s32 net_handle_msg_4_06(s32 a0, s32 a1, s32 a2, s32 reply) {
    if (net_msg_4_06_callback[0] != 0) {
        net_msg_4_06_callback[0](reply, net_msg_4_06_context[0]);
    }
    return 64;
}
