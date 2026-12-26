#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*clan_delete_message_reply_hook[])(void);
extern void (*net_session_close_session_reply_handler[])(void);
#define D_00211FA4 (D_00211FA4[0])
#define D_00212090 (D_00212090[0])

/* Reply callback for a network request: calls the handler at `clan_delete_message_reply_hook` if one is installed,
   with the reply arguments passed through unchanged. */
void net_forward_clan_delete_message_reply(void) {
    if (clan_delete_message_reply_hook) {
        clan_delete_message_reply_hook();
    }
}
