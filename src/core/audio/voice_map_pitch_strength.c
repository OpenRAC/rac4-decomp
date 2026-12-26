/* cflags: @divpad */
#include "common.h"
#include "names/core.h"

extern f32 func_00136638(f32 value);

// Clamps the probability, maps its scaled inverse through func_00136638 and returns a 0..1 position between the bounds.
f32 voice_map_pitch_strength(f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 t;

    if (fparg2 <= 0.0f) {
        fparg2 = 0.000001f;
    }
    if (fparg2 >= 1.0f) {
        fparg2 = 0.999999f;
    }
    t = func_00136638(1.0f - fparg2) * -10.0f;
    if (t < fparg0) {
        return 0.0f;
    }
    if (!(fparg1 < t)) {
        return (t - fparg0) / (fparg1 - fparg0);
    }
    return 1.0f;
}
