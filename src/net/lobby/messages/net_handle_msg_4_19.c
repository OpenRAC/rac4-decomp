/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x18];
    s32 status;
};

extern s32 D_00169CF4[];
extern s32 net_msg_4_19_context[];
extern s32 (*net_msg_4_19_callback)(void *, s32);

/* Handler for message 0x19 of class 4: clears a stored state word when the message's status is
   -0x3B6, then passes the message to the application's callback. Returns the message size, 0x1C
   bytes. */
s32 net_handle_msg_4_19(s32 arg0, s32 arg1, s32 arg2, Type1 *message) {
    if (message->status == -0x3B6) {
        D_00169CF4[0] = 0;
    }
    if (net_msg_4_19_callback != NULL) {
        net_msg_4_19_callback(message, net_msg_4_19_context[0]);
    }
    return 0x1C;
}
