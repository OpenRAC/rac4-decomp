#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern int (*net_msg_1_c5_callback[])(int, int);
extern int net_msg_1_c5_context[];

/* Handler for message 0xC5 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
/* Calls the optional registered hook (if any) with the 4th argument and the global at 0x1BC8C0, then returns 28. */
int net_handle_msg_1_c5(int arg0, int arg1, int arg2, int message) {
    if (net_msg_1_c5_callback[0] != 0) {
        net_msg_1_c5_callback[0](message, net_msg_1_c5_context[0]);
    }
    return 28;
}
