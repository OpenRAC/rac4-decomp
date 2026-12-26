#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 is_online_game;
extern u8 memcard_state[];
/* Queues a memory card load: job 32 when `is_online_game` is 1 (probably the multiplayer profile),
   else job 13 for save slot `slot`. */
void memcard_queue_load(s32 slot) {
    if (is_online_game == 1) {
        u8 *job = memcard_state;
        if (*(s32 *)(job + 0x1CC) < 0) {
            *(s32 *)(job + 0x1D0) = 0;
            *(s32 *)(job + 0x1CC) = 0x20;
        }
    } else {
        u8 *job_b = memcard_state;
        *(s16 *)(job_b + 0x18) = slot;
        *(s32 *)(job_b + 0x1B0) = 0;
        if (*(s32 *)(job_b + 0x1CC) < 0) {
            *(s32 *)(job_b + 0x1D0) = 0;
            *(s32 *)(job_b + 0x1CC) = 0xD;
        }
    }
}
