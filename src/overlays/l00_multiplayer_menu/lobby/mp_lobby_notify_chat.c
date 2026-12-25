#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern u8 *mp_session;

/* Calls the lobby's chat callback at +0x20, if set. */
void mp_lobby_notify_chat(void) {
    void (*callback)(void)=*(void(**)(void))(mp_session+0x20); if(callback)callback();
}
