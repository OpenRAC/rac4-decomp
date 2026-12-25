/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern s32 dme_get_local_time(s32 *arg0);
extern s32 func_01ED5778(void);
extern s32 net_lobby_state;

/* Polls `dme_get_local_time` and returns the result of func_01ED5778, or -15 when the library is not
   ready. */
s32 func_01ED6218__pal(void) {
    s32 local = 0;

    dme_get_local_time(&local);
    if (net_lobby_state == 1) {
        return func_01ED5778();
    }
    return -0xF;
}
