#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*channel_set_filter_reply_hook[])(void);
extern void (*net_session_close_session_reply_handler[])(void);
#define D_00212088 (D_00212088[0])
#define D_00212090 (D_00212090[0])

/* Reply callback for a network request: calls the handler at `channel_set_filter_reply_hook` if one is installed,
   with the reply arguments passed through unchanged. */
void net_forward_channel_set_filter_reply(void) {
    if (channel_set_filter_reply_hook) {
        channel_set_filter_reply_hook();
    }
}
