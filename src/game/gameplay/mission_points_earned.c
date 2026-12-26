#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} ChallengeDef;

typedef struct {
    u8 pad0[10];
    u8 points;
    u8 padB;
} ChallengeRecord;

typedef struct {
    ChallengeRecord entries[64];
    u8 pad300[4];
} LevelChallengeProgress;

extern LevelChallengeProgress level_progress[];
extern s32 challenge_id_get(s32, s32);
extern void *challenge_def_get(s32);

/* Sum the points for qualifying uncompleted entries. */
s32 mission_points_earned(void)
{
    s32 level, index;
    s32 points = 0;

    for (level = 1; level < 16; ++level) {
        for (index = 0; index < 64; ++index) {
            ChallengeRecord *entry = (ChallengeRecord *)((u8 *)level_progress + (index * 12 + ((level - 1) % 20) * 0x304));

            if ((s32)entry->points - 1 >= 0) {
                if (((ChallengeDef *)challenge_def_get(challenge_id_get(level, index)))->f18 != 0)
                    continue;
                if ((level == 1 || level == 21) && index < 9)
                    continue;
                {
                    ChallengeRecord *current = (ChallengeRecord *)((u8 *)level_progress + (index * 12 + ((level - 1) % 20) * 0x304));
                    s32 earned = current->points;
                    earned += points;
                    points = earned;
                }
            }
        }
    }
    return points;
}
