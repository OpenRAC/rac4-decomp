/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct NetSessionCallbacks {
    u8 pad0[0x24];
    void (*on_join_data)(s32, s32, u8 *);
} NetSessionCallbacks;

typedef struct JoinDataMessage {
    u8 f0[2];
    u8 join_data[0x40];
} JoinDataMessage;

extern NetSessionCallbacks *net_callbacks;

/* Passes the 0x40 bytes of a join message to the callback at +0x24, when the callbacks are set.
   Returns 0. */
s32 net_session_on_join_data(s32 arg0, s32 arg1, JoinDataMessage *message) {
    JoinDataMessage msg;

    if (net_callbacks != 0) {
        msg = *message;
        net_callbacks->on_join_data(-1, 0, msg.join_data);
    }
    return 0;
}
