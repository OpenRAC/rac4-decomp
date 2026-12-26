#include "common.h"
#include "names/game.h"

/* Return the 0x14 word of the first lookup's result minus the 0x10 word of the second's, plus one. */
extern void *challenge_set_get(s32 arg0);

/* Returns the number of challenges in a set: last id minus first id plus one. */
s32 challenge_set_count(s32 set_index) {
    void *temp_s1;
    void *temp_v0;

    temp_s1 = challenge_set_get(set_index);
    temp_v0 = challenge_set_get(set_index);
    return (*(s32 *)((u8 *)temp_s1 + 0x14) - *(s32 *)((u8 *)temp_v0 + 0x10)) + 1;
}
