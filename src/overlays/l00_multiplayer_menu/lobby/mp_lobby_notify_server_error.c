#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern u8 *mp_session;

/* Calls the lobby's server error callback at +0x24, if set. */
void mp_lobby_notify_server_error(void) {
    void (*callback)(void)=*(void(**)(void))(mp_session+0x24); if(callback)callback();
}
