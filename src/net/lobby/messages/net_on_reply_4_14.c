#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Net callback dispatch: if a callback is installed in `net_reply_4_14_callback` it is called
   with the function's 4th argument and the global `net_reply_4_14_user_data`, then 0x20 is
   returned. */
extern void (*net_reply_4_14_callback[])(int, int);
extern int net_reply_4_14_user_data[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 32, probably the size of the reply. The callback is the one `net_send_request_4_14`
   registers. */
int net_on_reply_4_14(int arg0, int arg1, int arg2, int reply) {
    if (net_reply_4_14_callback[0] != 0) {
        net_reply_4_14_callback[0](reply, net_reply_4_14_user_data[0]);
    }
    return 0x20;
}
