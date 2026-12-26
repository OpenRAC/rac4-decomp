/* cflags: @ee296 -Os -G0 */
#include "net_request.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern void *libc_memset(void *, s32, u32);
extern s32 net_slot_system_shutdown(void);
extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s16 D_00169D58;

/* Clears the service name and shuts down active request state. */
s32 func_01ED5D68__pal(void)
{
    libc_memset(net_session_key, 0, sizeof(net_session_key));
    if (net_lobby_state == 1) {
        net_slot_system_shutdown();
        net_lobby_connection = D_00169D58 = net_lobby_state = 0;
        return 0;
    }
    return -15;
}
