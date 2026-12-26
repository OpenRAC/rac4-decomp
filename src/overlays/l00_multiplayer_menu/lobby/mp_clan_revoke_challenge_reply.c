#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;
/* Reply handler for the revoke challenge request: clears its busy flag in the clan object and
   stores the reply's result code. */
void mp_clan_revoke_challenge_reply(void *reply) {
    void *clan;

    clan = (*(void **)((u8 *)mp_session + 0x3C));
    (*(s8 *)((u8 *)(clan) + 0xA0)) = 0;
    (*(s32 *)((u8 *)(clan) + 0xA4)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
