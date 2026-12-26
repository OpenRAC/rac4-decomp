#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*game_list_add_filter_reply_hook[])(void);
extern void (*net_session_close_session_reply_handler[])(void);
#define D_00212038 (D_00212038[0])
#define D_00212090 (D_00212090[0])

/* Reply callback for a network request: calls the handler at `game_list_add_filter_reply_hook` if one is installed,
   with the reply arguments passed through unchanged. */
void net_forward_game_list_add_filter_reply(void) {
    if (game_list_add_filter_reply_hook) {
        game_list_add_filter_reply_hook();
    }
}

/* Reply callback for a network request: calls the handler at `net_session_close_session_reply_handler` if one is installed,
   with the reply arguments passed through unchanged. */
void net_forward_session_close_session_reply(void) {
    if (net_session_close_session_reply_handler) {
        net_session_close_session_reply_handler();
    }
}
