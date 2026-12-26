#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 mp_lobby_started[];
extern s32 net_shutdown(void);
extern void net_lobby_stop(void);
extern void mp_session_disconnect(void *);

/* Stops the network lobby: clears a profile byte, shuts down the lobby's connection if flagged,
   then shuts down networking. Returns 1. */
s32 mp_lobby_stop(void *lobby) {
    void *connection;

    mp_lobby_started[0] = 0;
    connection = *(void **)((u8 *)lobby + 0x64);
    if (*(u8 *)((u8 *)connection + 0x11E) != 0) {
        mp_session_disconnect(connection);
    }
    net_lobby_stop();
    net_shutdown();
    return 1;
}
