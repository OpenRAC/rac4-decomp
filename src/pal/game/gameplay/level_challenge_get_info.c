#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"
typedef struct {
    u8 pad00[0xC];
    s32 first, second;
    u8 pad14[8];
    s32 third, fourth, percentage;
} ChallengeRecord;
typedef struct {
    s32 first, second, third, percentage, fourth;
    u8 completed;
} ChallengeInfo;
extern s32 level_challenge_find_index(s32 item, s32 index);
extern const ChallengeRecord *level_challenge_def_get(s32 record);
extern u8 level_challenge_flags[];
/* Both calls in the only resident caller, 4CF500, pass its loop index:
 * s5 starts at0 (4CF5D8), increments after the second call (4CF740),
 * and continues only below15 (4CF780..4CF7A8).  Thus the bit shift below
 * is the original index0..14 after subtracting the encoded group. */
void level_challenge_get_info(s32 level, s32 index, ChallengeInfo *info)
{
    const ChallengeRecord *record;
    s32 group;
    if (index < 30)
        index = (s32)((u32)(((s32)((u32)level - 1) % 20) * 30) + (u32)index);
    record = level_challenge_def_get(level_challenge_find_index(level, index));
    group = (s32)((u32)level - 1) % 20;
    info->first = record->first;
    info->second = record->second;
    info->third = record->third;
    info->percentage = (s32)((f32)record->percentage * 0.01f) * 100;
    info->fourth = record->fourth;
    info->completed = (*(s32 *)((u32)level_challenge_flags + ((u32)group << 2)) >> ((u32)index - (u32)(group * 30))) & 1;
}
