#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 prefix[0x20];
    s32 value;
} ChallengeDef;
extern s32 func_0054AB08(s32, s32);
extern void *func_0054A998(s32);
extern s32 func_0045CB50(void);
extern s32 current_level;
extern f32 challenge_mode_bolt_scale[];
extern u8 level_progress[];

/* Returns the reward at +0x20 of a challenge's definition: in challenge mode scaled by the
   level's factor and rounded down to thousands, else halved for each completion and 0 from the
   third. */
s32 func_0046B3B8(s32 level_id, s32 index)
{
    ChallengeDef *config = func_0054A998(func_0054AB08(level_id, index));
    s32 value = config->value;

    if (func_0045CB50()) {
        value = (s32)((f32)value * challenge_mode_bolt_scale[(current_level - 1) % 20]);
        value /= 1000;
        value *= 1000;
    } else {
        s32 level = level_progress[index * 12 + ((level_id - 1) % 20) * 0x304 + 9];
        if (level >= 3)
            value = 0;
        else if (level)
            value >>= level;
    }
    return value;
}
