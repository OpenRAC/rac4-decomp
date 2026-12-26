#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;
/* Reply callback that ends the wait at +0xC of the game list and stores the reply status at
   +0x10. */
void mp_game_list_remove_filter_reply(void *reply) {
    void *list;

    list = (*(void **)((u8 *)mp_session + 0x44));
    (*(s8 *)((u8 *)(list) + 0xC)) = 0;
    (*(s32 *)((u8 *)(list) + 0x10)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
