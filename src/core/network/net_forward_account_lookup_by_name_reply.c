#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*D_00211F74[])(void);
extern void (*net_session_close_session_reply_handler[])(void);
#define D_00211F74 (D_00211F74[0])
#define D_00212090 (D_00212090[0])

/* Calls the function pointer at D_00211F74 if it is set. */
void net_forward_account_lookup_by_name_reply(void) {
    if (D_00211F74) {
        D_00211F74();
    }
}
