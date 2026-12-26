/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct CallbackMessage CallbackMessage;
struct CallbackMessage {
    s32 f0;
    char _p4[0xC];
    s32 f10;
};

extern s32 (*net_disconnect_callback)(s32, s32);
extern s32 net_disconnect_done[];

/* Sets `net_disconnect_done` to 1, calls the one-shot callback in `net_disconnect_callback` with two words of the message,
   and clears it. */
void net_run_pending_callback(CallbackMessage *message) {
    net_disconnect_done[0] = 1;
    if (net_disconnect_callback != NULL) {
        net_disconnect_callback(message->f0, message->f10);
    }
    net_disconnect_callback = NULL;
}
