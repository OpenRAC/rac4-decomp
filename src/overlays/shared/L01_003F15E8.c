/* cflags: */
/* C from the PAL source src/pal/overlays/shared/L01_003F1E80.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0x3B];
    u8 f3B;
    char _p3C[0x4C - 0x3C];
    s32 spawn_frame;
} FlareShotVars;

typedef struct {
    char _p0[0xAC];
    FlareShotVars *fAC;
} Type1;

s32 straight_shot_flare_checked_frame = 0;
s32 straight_shot_flare_age_threshold = 0;
extern s32 game_frame_count;
extern s32 straight_shot_age_histogram[];

/* Once per frame, sets `straight_shot_flare_age_threshold` to the first of the 27 counters at `straight_shot_age_histogram` whose running sum reaches 26
   and clears them; then counts the age of fAC->f4C (in units of 4, clamped to 0..26) and returns whether it is
   at least `straight_shot_flare_age_threshold`. Returns 0 when fAC->f3B is clear. */
s32 func_L01_003F15E8(Type1 *arg0) {
    FlareShotVars *sub = arg0->fAC;
    s32 sum;
    s32 i;
    s32 age;

    if (sub->f3B == 0) {
        return 0;
    }
    if (straight_shot_flare_checked_frame != game_frame_count) {
        straight_shot_flare_age_threshold = 27;
        sum = 0;
        for (i = 0; i < 27; i++) {
            sum += straight_shot_age_histogram[i];
            if (sum >= 26) {
                straight_shot_flare_age_threshold = i;
                break;
            }
        }
        for (i = 26; i >= 0; i--) {
            straight_shot_age_histogram[i] = 0;
        }
        straight_shot_flare_checked_frame = game_frame_count;
    }
    age = (game_frame_count - sub->spawn_frame) >> 2;
    if (age >= 27) {
        age = 26;
    }
    if (age < 0) {
        age = 0;
    }
    straight_shot_age_histogram[age]++;
    return age >= straight_shot_flare_age_threshold;
}
