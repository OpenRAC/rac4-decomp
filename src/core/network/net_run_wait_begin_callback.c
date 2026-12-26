#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*net_wait_begin_callback[])(void);
extern void (*net_session_close_session_reply_handler[])(void);
#define D_00172414 (D_00172414[0])
#define D_00212090 (D_00212090[0])

/* Calls the network wait-begin callback if one is set. */
void net_run_wait_begin_callback(void) {
    if (net_wait_begin_callback) {
        net_wait_begin_callback();
    }
}
