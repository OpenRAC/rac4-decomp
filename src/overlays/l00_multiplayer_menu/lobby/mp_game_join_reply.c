#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *mp_session;

/* Passes the join reply to the callback at +0x424 of the game object, then clears the object's
   first byte when the reply's +0x8C byte is set. */
void mp_game_join_reply(void *reply) {
    void *game = *(void **)((u8 *)mp_session + 0x48);

    if (*(void (**)(void *))((u8 *)game + 0x424) != 0) {
        (*(void (**)(void *))((u8 *)game + 0x424))(reply);
    }
    if (*(u8 *)((u8 *)reply + 0x8C) != 0) {
        *(u8 *)((u8 *)game + 0) = 0;
    }
}
