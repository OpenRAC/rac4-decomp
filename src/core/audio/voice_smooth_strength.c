#include "common.h"
#include "names/core.h"
/* Adjusts a strength from the energy level, the previous strength and the period, raising weak
   values. */
f32 voice_smooth_strength(f32 score, f32 strength, f32 previous, f32 period, f32 previous_period)
{
    if (score <= 0.01f)
        strength = 0.0f;
    if (score >= 0.45f) {
        score -= 0.45f;
        if (score * (period * 0.5f) < 1.0f)
            score += 0.0714285746216774f;
        if (strength < score)
            strength = score;
    }
    if (strength < previous && previous >= 0.0714285746216774f) {
        if (period < previous_period * 1.25f && period > previous_period * 0.8f)
            strength = strength * 0.7f + previous * 0.3f;
        if (strength < 0.0714285746216774f)
            strength += 0.0714285746216774f;
    }
    return strength;
}
