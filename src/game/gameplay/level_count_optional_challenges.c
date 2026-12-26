#include "common.h"
#include "names/game.h"

extern s32 challenge_is_selectable(s32 arg0, s32 arg1);
extern void *challenge_def_get(s32 arg0);
extern s32 challenge_set_count(s32 arg0);
extern s32 level_get_challenge_set(s32 arg0);
extern s32 challenge_id_get(s32 arg0, s32 arg1);

/* Counts the entries of arg0 whose tag is 1 and that `challenge_is_selectable` reports set. */
s32 level_count_optional_challenges(s32 arg0)
{
    s32 count;
    s32 n;
    s32 i;
    s32 flag;
    s32 next;

    count = 0;
    n = challenge_set_count(level_get_challenge_set(arg0));
    for (i = 0; i < n; i++) {
        if (*(s32 *)((char *)challenge_def_get(challenge_id_get(arg0, i)) + 0x14) == 1) {
            flag = challenge_is_selectable(arg0, i);
            next = count + 1;
            if (flag) {
                count = next;
            }
        }
    }
    return count;
}
