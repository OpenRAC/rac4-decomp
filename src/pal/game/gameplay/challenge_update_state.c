#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 field_0;
    s32 field_4;
    u8 flags;
} ChallengeProgress;

extern u8 level_progress[];

s32 challenge_id_get(s32 arg0, s32 arg1);
void *challenge_def_get(s32 arg0);
s32 challenge_def_is_available(s32 arg0);

/* Sets bit 0 of a challenge's progress flags unless its definition's word at +0x18 is 1, and bit
   1 when `challenge_def_is_available` accepts the challenge. */
void challenge_update_state(s32 level, s32 index)
{
    if (*(s32 *)((u8 *)challenge_def_get(challenge_id_get(level, index)) + 0x18) != 1) {
        ((ChallengeProgress *)((level - 1) % 0x14 * 0x304 + index * 0xC + (s32)level_progress))->flags |= 1;
    }
    if ((u8)challenge_def_is_available(challenge_id_get(level, index)) != 0) {
        ((ChallengeProgress *)((level - 1) % 0x14 * 0x304 + index * 0xC + (s32)level_progress))->flags |= 2;
    }
}
