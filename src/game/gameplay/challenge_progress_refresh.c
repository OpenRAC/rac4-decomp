#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 b[4];
} TrackedChallengeIds;

typedef struct {
    u8 pad0[8];
    u8 flags;
    u8 pad9[3];
} TypeSub;

typedef struct {
    TypeSub challenges[64];
    u8 flags;
    u8 pad301[3];
} TypeElem;

extern void challenge_level_update_flags(s32);
extern TrackedChallengeIds challenge_tracked_indices[];
extern TypeElem level_progress_short[];

s32 new_level_mask = 0;
s32 challenge_new_special_bits = 0;

/* Updates the flags of levels 1 to 15 and records in two masks which levels, and which of four
   tracked challenges of level 1, became unlocked. */
void challenge_progress_refresh(void) {
    TrackedChallengeIds tracked = challenge_tracked_indices[0];
    s32 old_mask = 0;
    s32 i, level, k;

    for (i = 0; i < 4; i++) {
        TypeSub *sub = &level_progress_short[0].challenges[tracked.b[i]];
        s32 v = sub->flags;
        if ((v >> 1) & 1) {
            old_mask |= 1 << i;
        }
    }
    new_level_mask = 0;
    for (level = 1; level < 16; level++) {
        TypeElem *e = &level_progress_short[(level - 1) % 20];
        s32 v1 = e->flags;
        s32 was_unlocked = (v1 >> 1) & 1;
        challenge_level_update_flags(level);
        if (!was_unlocked) {
            s32 v2 = e->flags;
            if ((v2 >> 1) & 1) {
                new_level_mask |= 1 << level;
            }
        }
    }
    challenge_level_update_flags(1);
    challenge_new_special_bits = 0;
    for (k = 0; k < 4; k++) {
        if ((((old_mask >> k) ^ 1) & 1)) {
            TypeSub *sub = &level_progress_short[0].challenges[tracked.b[k]];
            s32 v = sub->flags;
            if ((v >> 1) & 1) {
                challenge_new_special_bits |= 1 << k;
            }
        }
    }
}
