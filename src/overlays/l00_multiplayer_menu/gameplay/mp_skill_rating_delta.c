/* cflags: @divpad -ffast-math -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x165C];
    f32 f165C;
    f32 f1660;
    f32 f1664;
    f32 f1668;
    f32 f166C;
    f32 f1670;
    f32 f1674;
    f32 f1678;
} SkillTuning;

#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern SkillTuning online_session_state;
extern f32 float_clamp_mp_menu(f32, f32, f32);
extern f32 mp_skill_scale_difference(s32 a, s32 b, f32 x, f32 y);

/* A part of a change in rank on top of another. */
static __inline__ f32 add(f32 a, f32 b) {
    return a + b;
}

/* The change in rank for a result: less near the bottom and the top of the range, and a bonus for low ranks. */
f32 mp_skill_rating_delta(s32 a, s32 b, f32 x, f32 y) {
    s32 difference = a - b;
    f32 sign = 1.0f;
    f32 change;
    f32 scale;
    f32 bonus;
    f32 low;
    SkillTuning *tuning;

    if (difference < 0) {
        sign = -1.0f;
    }
    change = mp_skill_scale_difference(a, b, x, y);
    scale = 1.0f;
    if (x < online_session_state.f1664 + online_session_state.f1660 && difference < 0) {
        scale = MAX((x - online_session_state.f1660) / online_session_state.f1664, 0.0f);
    } else if (online_session_state.f166C - online_session_state.f1668 < x && difference > 0) {
        scale = float_clamp_mp_menu((online_session_state.f166C - x) / online_session_state.f1668, online_session_state.f1670, 1.0f);
    }
    tuning = &online_session_state;
    bonus = 0.0f;
    low = tuning->f1674;
    /* FAKEMATCH: the second test is never true and leaves no code. The disc adds the product to the 0 in bonus, but under
     * -ffast-math cse.c folds 0 + x while it knows that bonus is 0; the test's jump keeps a label in front of the sum, where
     * cse.c forgets the value. */
    if (x < low || bonus != 0.0f) {
        f32 share = (low - x) / low;

        bonus = add(share * tuning->f1678, bonus);
    }
    return change * scale * tuning->f165C * sign + bonus;
}
