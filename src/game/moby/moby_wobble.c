/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xF0];
    f32 tilt_x;
    f32 tilt_y;
};

f32 math_cos(f32);
f32 math_sin(f32);
f32 angle_add(f32, f32);

/* Sets a moby's two tilt values from an amplitude and two phase angles (amplitude times cos a
   cos b and cos a sin b), then advances both phases. */
void moby_wobble(Type1 *moby, f32 *tilt_phase, f32 *direction_phase, f32 amplitude, f32 tilt_step, f32 direction_step) {
    f32 temp_f20;
    f32 temp_f20_2;

    temp_f20 = math_sin(*tilt_phase);
    moby->tilt_x = (f32) (amplitude * temp_f20 * math_sin(*direction_phase));
    temp_f20_2 = math_sin(*tilt_phase);
    moby->tilt_y = (f32) (amplitude * temp_f20_2 * math_cos(*direction_phase));
    *tilt_phase = angle_add(*tilt_phase, tilt_step);
    *direction_phase = angle_add(*direction_phase, direction_step);
}
