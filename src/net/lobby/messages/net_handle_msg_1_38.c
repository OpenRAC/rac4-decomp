#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Net: invokes the installed handler with the new payload and the connection state, then returns 144. */
extern int net_msg_1_38_callback[4];
extern int net_msg_1_38_context[4];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 144, probably the size of the reply. */
int net_handle_msg_1_38(int arg0, int arg1, int arg2, int reply) {
    int x = reply;
    if (net_msg_1_38_callback[0] != 0) {
        ((void (*)(int, int))net_msg_1_38_callback[0])(x, net_msg_1_38_context[0]);
    }
    return 0x90;
}
