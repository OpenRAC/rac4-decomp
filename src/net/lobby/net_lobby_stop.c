/* cflags: @ee296 -Os -G0 */
#include "common.h"

#include "net_request.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, u32);
extern s32 net_slot_system_shutdown(void);
extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s16 D_00169CD8;

/* Clears the service name and shuts down active request state. */
s32 net_lobby_stop(void)
{
    libc_memset(net_session_key, 0, sizeof(net_session_key));
    if (net_lobby_state == 1) {
        net_slot_system_shutdown();
        net_lobby_connection = D_00169CD8 = net_lobby_state = 0;
        return 0;
    }
    return -15;
}
