#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006D9BC0 (src/levels/39_multiplayer_menu/L39_006D8E90.c, GPL-3.0), the same code in both games. */

typedef struct MpFindReplyLobby {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x38];
    s32 f50;
    s32 f54;
} MpFindReplyLobby;
extern MpFindReplyLobby *mp_session;
extern MpFindReplyLobby *mp_session;
typedef struct { u8 b[0x70]; } FindResult;
/* Find reply callback: ends the wait and copies the 0x70-byte result into the player lookup
   object. */
void mp_player_lookup_find_reply(FindResult *result) {
    u8 *lookup = *(u8 **)((u8 *)mp_session + 0x5C);
    lookup[0x14C] = 0;
    *(FindResult *)(lookup + 0x150) = *result;
}
