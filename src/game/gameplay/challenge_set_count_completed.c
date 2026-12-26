#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0[9];
    u8 completed;
    u8 fA[2];
} ChallengeRecord;

extern ChallengeRecord level_progress[];

/* Counts how many of the fixed challenge ids of set `set` (0 to 4, two or three ids each) have
   byte 9 of their saved record set, probably completed. */
s32 challenge_set_count_completed(u32 set)
{
    s32 challenge_ids[4];
    s32 count = 0;
    s32 id_count = 0;
    s32 i;

    switch (set) {
    case 0:
        challenge_ids[id_count++] = 10;
        challenge_ids[id_count++] = 11;
        break;
    case 1:
        challenge_ids[id_count++] = 12;
        challenge_ids[id_count++] = 14;
        break;
    case 2:
        challenge_ids[id_count++] = 16;
        challenge_ids[id_count++] = 19;
        challenge_ids[id_count++] = 20;
        break;
    case 3:
        challenge_ids[id_count++] = 22;
        challenge_ids[id_count++] = 24;
        break;
    case 4:
        challenge_ids[id_count++] = 26;
        challenge_ids[id_count++] = 36;
        break;
    }

    for (i = 0; i < id_count; i++) {
        ChallengeRecord *p = &level_progress[challenge_ids[i]];
        if (p->completed) {
            count++;
        }
    }
    return count;
}
