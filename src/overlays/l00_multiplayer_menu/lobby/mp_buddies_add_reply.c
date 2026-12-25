#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;
/* Add-buddy reply: clears the add wait flag and saves the reply status. */
void mp_buddies_add_reply(void *reply) {
    void *buddies;

    buddies = (*(void **)((u8 *)mp_session + 0x38));
    (*(s8 *)((u8 *)(buddies) + 0x14)) = 0;
    (*(s32 *)((u8 *)(buddies) + 0x18)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
