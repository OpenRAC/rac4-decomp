/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_msg_client_version[];

/* Returns the global word at 0x169538. */
s32 net_session_get_client_version(void) {
    return rt_msg_client_version[0];
}
