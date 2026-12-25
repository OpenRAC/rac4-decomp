#include "common.h"
#include "names/net.h"

/* Net callback dispatch: if a callback is installed in D_001BCA70 it is called
   with the function's 4th argument and the global D_001BC878, then 0x20 is
   returned. */
extern void (*D_001BCA70[])(int, int);
extern int D_001BC878[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 32, probably the size of the reply. The callback is the one `net_send_request_4_14`
   registers. */
int net_on_reply_4_14(int arg0, int arg1, int arg2, int reply) {
    if (D_001BCA70[0] != 0) {
        D_001BCA70[0](reply, D_001BC878[0]);
    }
    return 0x20;
}
