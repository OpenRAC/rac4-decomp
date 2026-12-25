#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*NetHook)(s32, s32);

extern NetHook net_msg_4_2b_callback[];
extern s32 net_msg_4_2b_context[];

/* Handler for message 0x2B of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 36 bytes. */
// Calls the registered network hook with the fourth argument and a global value, then returns 36.
s32 net_handle_msg_4_2b(s32 unused0, s32 unused1, s32 unused2, s32 message) {
    if (net_msg_4_2b_callback[0] != 0) {
        net_msg_4_2b_callback[0](message, net_msg_4_2b_context[0]);
    }
    return 0x24;
}
