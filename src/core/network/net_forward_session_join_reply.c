#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*D_002120A8[])(void);
extern void (*net_session_close_session_reply_handler[])(void);
#define D_002120A8 (D_002120A8[0])
#define D_00212090 (D_00212090[0])

/* Reply callback for a network request: calls the handler at D_002120A8 if one is installed,
   with the reply arguments passed through unchanged. */
void net_forward_session_join_reply(void) {
    if (D_002120A8) {
        D_002120A8();
    }
}
