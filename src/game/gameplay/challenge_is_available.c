#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    s32 bolt_cost;
    s32 type;
    s32 subtype;
    s32 level;
    s32 prerequisite_id;
    s32 bit;
} ChallengeRequirement;
extern s32 challenge_requirement_met(const ChallengeRequirement *state);
extern s32 challenge_id_get_set_index(s32 id, s32 *row);
extern s32 player_dread_points[];
extern u8 tip_seen_bits[];
typedef struct {
    u8 unknown0[9];
    u8 unlocked;
    u8 unknownA[2];
} Record;
extern Record level_progress[];
/* Returns 1 if a challenge's requirements are met: its counter tests pass, the bolts cover its
   cost, any prerequisite challenge is marked done and any required bit is set. */
s32 challenge_is_available(ChallengeRequirement *requirement)
{
    if (!challenge_requirement_met(requirement))
        return 0;
    if (player_dread_points[0] < requirement->bolt_cost)
        return 0;
    if ((u32)requirement->prerequisite_id + 1 >= 2) {
        s32 level;
        s32 challenge_index = challenge_id_get_set_index(requirement->prerequisite_id, &level);
        u32 offset = (u32)challenge_index * 12 + (u32)((s32)((u32)level - 1) % 20) * 0x304;
        Record *progress = (Record *)((u32)level_progress + offset);
        if (!progress->unlocked)
            return 0;
    }
    if (requirement->bit != -1) {
        u32 bits = *(u32 *)((u32)tip_seen_bits + (((u32)requirement->bit >> 5) << 2));
        if (!(bits & (1u << (requirement->bit & 31))))
            return 0;
    }
    return 1;
}
