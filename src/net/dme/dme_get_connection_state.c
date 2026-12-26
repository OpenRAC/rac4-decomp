/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_connections_short[];

/* Looks up arg1 in the four words at `dme_connections_short` and stores its word at 0x454 in arg0; 0 on success, 0x17 otherwise. */
s32 dme_get_connection_state(s32 *arg0, void *arg1) {
    u32 i;

    if (arg0 == NULL) {
        return 0x17;
    }
    if (arg1 != NULL) {
        for (i = 0; i < 4; i++) {
            if ((s32)arg1 == dme_connections_short[i]) {
                *arg0 = *(s32 *)((char *)arg1 + 0x454);
                return 0;
            }
        }
    }
    *arg0 = 0;
    return 0x17;
}
