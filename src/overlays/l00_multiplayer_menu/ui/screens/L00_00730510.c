/* cflags: -Wuninitialized */
#include "common.h"
#include "names/level_00.h"

extern u8 *mp_session;
extern s32 D_172160[];
extern char D_L00_00220F70[];
extern s32 func_L00_0076EAE8(u8 *, s32, char *, s32, s32, s32, s32);

/* Asks the online object at session offset 0x48 to join the entry with the given id, with an
   empty password text, and returns the result; also sets a flag in the net state. */
s32 func_L00_00730510(void *menu, s32 entry_id)
{
    u8 *lobby_service = *(u8 **)(mp_session + 0x48);

    D_172160[5] = 1;
    return func_L00_0076EAE8(lobby_service, entry_id, D_L00_00220F70, 0, 0, 0, -1);
}
