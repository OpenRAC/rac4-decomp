#include "common.h"
#include "names/pal/levels.h"

void mp_game_list_clear_queues(s32 object, u8 *arg1);

/* Resets the game list: clears its flags, sets the refresh interval to 10000 and empties both
   queues. */
void mp_game_list_reset(void *list) {
    (*(s32 *)((s8 *)(list) + (0x18))) = 0x2710;
    (*(s8 *)((s8 *)(list) + (0))) = 0;
    (*(s8 *)((s8 *)(list) + (0xC))) = 0;
    (*(s8 *)((s8 *)(list) + (0x14))) = 0;
    (*(s32 *)((s8 *)(list) + (0x1C))) = -1;
    (*(s8 *)((s8 *)(list) + (0x20))) = 0;
    (*(s32 *)((s8 *)(list) + (0x24))) = -1;
    (*(s32 *)((s8 *)(list) + (0x28))) = -1;
    mp_game_list_clear_queues((*(s32 *)((s8 *)(list) + (0x48))), (u8 *)list + 0x30);
}
