#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern int net_msg_4_24_callback[];
extern int net_msg_4_24_context[];

/* Calls the callback stored in `net_msg_4_24_callback`[0] (if it is set) with the fourth argument and `net_msg_4_24_context`[0], then returns 108. */
int net_handle_msg_4_24(int arg0, int arg1, int arg2, int reply) {
    int (*temp_v1)(int, int) = (int (*)(int, int))net_msg_4_24_callback[0];
    int arg = reply;

    if (temp_v1 != 0) {
        temp_v1(arg, net_msg_4_24_context[0]);
    }
    return 0x6C;
}
