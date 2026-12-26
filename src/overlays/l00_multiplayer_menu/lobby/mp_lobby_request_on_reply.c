#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern s8 mp_lobby_request_reply_received;
/* Sets a global flag when the byte at offset 0x30 of the object is nonzero. */
void mp_lobby_request_on_reply(void *object) {
    if ((*(u8 *)((u8 *)(object) + 0x30)) != 0) {
        mp_lobby_request_reply_received = 1;
    }
}
