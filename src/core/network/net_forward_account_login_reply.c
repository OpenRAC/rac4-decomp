#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*account_login_reply_hook[])(void);
extern void (*net_session_close_session_reply_handler[])(void);
#define D_00211F78 (D_00211F78[0])
#define D_00212090 (D_00212090[0])

/* Calls the function pointer at `account_login_reply_hook` if it is set. */
void net_forward_account_login_reply(void) {
    if (account_login_reply_hook) {
        account_login_reply_hook();
    }
}
