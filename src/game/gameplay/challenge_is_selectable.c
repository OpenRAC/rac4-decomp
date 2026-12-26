#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x8];
    u8 flags;
    u8 is_completed;
    u8 padA[0x2];
} ChallengeRecord;

typedef struct {
    ChallengeRecord challenges[0x40];
    u8 flags;
    u8 pad301[0x3];
} LevelChallengeProgress;

extern void *challenge_def_get(s32 arg0);
extern s32 challenge_id_get(s32 arg0, s32 arg1);
extern u8 level_progress_short[];

/* Returns whether challenge arg1 of level arg0 can be chosen. On levels 1 and 21 only the last
   of the unfinished type-0 ones of the first eight qualifies; elsewhere it needs to be completed
   before, have type nonzero, or have the level's flag bit 3. */
s32 challenge_is_selectable(s32 level, s32 index)
{
    ChallengeRecord *progress;
    s32 flags;
    s32 i;

    progress = (ChallengeRecord *)(index * 0xC + (level - 1) % 0x14 * 0x304 + (s32)level_progress_short);
    flags = progress->flags;
    if (!(flags & 1)) {
        return 0;
    }
    if (level == 1 || level == 0x15) {
        if (index >= 8) {
            return 0;
        }
        if (!((flags >> 1) & 1) && index != 0) {
            return 0;
        }
        if (*(s32 *)((u8 *)challenge_def_get(challenge_id_get(level, index)) + 0x14) != 0) {
            return 0;
        }
        for (i = 0; i < 8; i++) {
            s32 f8_i = ((ChallengeRecord *)((level - 1) % 0x14 * 0x304 + i * 0xC + (s32)level_progress_short))->flags;
            if (((f8_i >> 1) & 1) &&
                *(s32 *)((u8 *)challenge_def_get(challenge_id_get(level, i)) + 0x14) == 0 &&
                i > index) {
                return 0;
            }
        }
        return 1;
    } else {
        s32 f300 = ((LevelChallengeProgress *)((level - 1) % 0x14 * 0x304 + (s32)level_progress_short))->flags;
        if ((f300 >> 3) & 1) {
            return 1;
        }
        if (*(s32 *)((u8 *)challenge_def_get(challenge_id_get(level, index)) + 0x14) != 0) {
            return 1;
        }
        if (progress->is_completed != 0) {
            return 0;
        }
        return 1;
    }
}
