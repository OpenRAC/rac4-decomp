#include "common.h"
#include "names/net.h"

typedef void (*handler_t)(s32, s32);

extern handler_t D_001BCA30[];
extern s32 D_001BC838[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 260, probably the size of the reply. */
/* Calls the optional registered handler with the 4th argument and a global value, then returns 0x104. */
s32 net_handle_msg_1_4a(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    handler_t fn = D_001BCA30[0];
    if (fn != 0) {
        fn(reply, D_001BC838[0]);
    }
    return 0x104;
}
