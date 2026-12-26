#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    Type4 prefix;
    u8 pad[0x15F0 - sizeof(Type4)];
    s16 thresholds[10];
} ProfileThresholdView;

/* Returns the skill level, 1 to 10, for a rating: the first of ten thresholds above it, else 10. */
s32 mp_skill_level(f32 rating)
{
    const ProfileThresholdView *profile = (const ProfileThresholdView *)&online_session_state_pal;
    const s16 *threshold = profile->thresholds;
    s32 i;

    for (i = 0; i < 10; i++, threshold++) {
        if (rating < (f32)*threshold) {
            return i + 1;
        }
    }

    return 10;
}

/* Lower bound of a profile threshold bucket: 0 for bucket 1, otherwise the preceding threshold. */
f32 mp_skill_level_floor(s32 level)
{
    if (level == 1) {
        return 0.0f;
    }
    return (f32)((const ProfileThresholdView *)&online_session_state_pal)->thresholds[level - 2];
}
