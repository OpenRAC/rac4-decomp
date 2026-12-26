#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 challenge_is_selectable(s32 arg0, s32 arg1);
extern void *challenge_def_get(s32 arg0);
extern s32 challenge_set_count(s32 arg0);
extern s32 level_get_challenge_set(s32 arg0);
extern s32 challenge_id_get(s32 arg0, s32 arg1);
extern u8 level_progress[];

/* Counts the challenges of level arg0 whose descriptor word at 0x14 is 1, that `challenge_is_selectable`
   accepts and whose saved record has byte 9 set (probably completed). */
s32 level_count_completed_optional_challenges(s32 level)
{
    s32 i = 0;
    s32 count = 0;
    s32 challenge_count = challenge_set_count(level_get_challenge_set(level));

    for (; i < challenge_count; i++) {
        if (*(s32 *)((char *)challenge_def_get(challenge_id_get(level, i)) + 0x14) == 1) {
            if (challenge_is_selectable(level, i)) {
                if (level_progress[((level - 1) % 20) * 0x304 + i * 12 + 9]) {
                    count++;
                }
            }
        }
    }
    return count;
}
