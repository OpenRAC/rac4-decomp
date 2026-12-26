/* cflags: */
/* C from the PAL source src/pal/overlays/shared/straight_shot_exceeds_count_limit.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0x3B];
    u8 f3B;
    char _p3C[0x4C - 0x3C];
    s32 spawn_frame;
} StraightShotVars;

typedef struct {
    char _p0[0xAC];
    StraightShotVars *fAC;
} Type1;

s32 straight_shot_limit_checked_frame = 0;
s32 straight_shot_limit_age_bucket = 0;
extern s32 game_frame_count;
extern s32 straight_shot_age_histogram[];

/* Returns whether a shot is older than the newest 26, for `straight_shot_update` to delete it. Once per frame,
   sets `straight_shot_limit_age_bucket` to the first of the 27 counters at `straight_shot_age_histogram` whose
   running sum reaches 26 and clears them; each call counts the age of its shot, in units of 4 frames up to 26.
   Returns 0 when the shot's flag f3B is clear. */
s32 straight_shot_exceeds_count_limit(Type1 *arg0) {
    StraightShotVars *sub = arg0->fAC;
    s32 sum;
    s32 i;
    s32 age;

    if (sub->f3B == 0) {
        return 0;
    }
    if (straight_shot_limit_checked_frame != game_frame_count) {
        straight_shot_limit_age_bucket = 27;
        sum = 0;
        for (i = 0; i < 27; i++) {
            sum += straight_shot_age_histogram[i];
            if (sum >= 26) {
                straight_shot_limit_age_bucket = i;
                break;
            }
        }
        for (i = 26; i >= 0; i--) {
            straight_shot_age_histogram[i] = 0;
        }
        straight_shot_limit_checked_frame = game_frame_count;
    }
    age = (game_frame_count - sub->spawn_frame) >> 2;
    if (age >= 27) {
        age = 26;
    }
    if (age < 0) {
        age = 0;
    }
    straight_shot_age_histogram[age]++;
    return age >= straight_shot_limit_age_bucket;
}
