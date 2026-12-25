/* cflags: @divpad */
#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern Type4 online_session_state;

extern s32 mp_skill_level(f32 arg0);
extern f32 mp_skill_level_floor(s32 arg0);
extern s32 libc_sprintf(s8 *, s8 *, ...);
extern s8 D_00221908[];

typedef struct Profile {
    u8 pad0[0x15F0];
    s16 f15F0[10];
} Profile;

/* Formats a rating as its skill level and the percentage of the way to the next level (0 at
   level 10). */
void mp_skill_level_format(s32 rating, s8 *out)
{
    f32 points = rating;
    s32 level = mp_skill_level(points);
    f32 base = mp_skill_level_floor(level);
    f32 span = ((Profile *)&online_session_state)->f15F0[level - 1] - base;
    f32 frac;

    if (level < 10) {
        frac = (points - base) / span;
    } else {
        frac = 0.0f;
    }
    libc_sprintf(out, D_00221908, level, (s32)(frac * 100.0f));
}
