#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;
/* Remove-buddy reply: clears the remove wait flag and saves the reply status. */
void mp_buddies_remove_reply(void *reply) {
    void *buddies;

    buddies = (*(void **)((u8 *)mp_session + 0x38));
    (*(s8 *)((u8 *)(buddies) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(buddies) + 0x20)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
