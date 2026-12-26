/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_current_server_short[];
/* Stores the global buffer address; a null output returns 0x17. */
s32 dme_get_current_server(s32 **arg0) {
    if (arg0 == NULL) return 0x17;
    *arg0 = dme_current_server_short;
    return 0;
}
