/* cflags: */
/* Same code as `anim_passed_frame` (catalogue fingerprint), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 moby_compute_anim_time();

/* Returns 1 when the animation passed the given frame during its last step, forward or backward
   by the speed at +0x48, comparing in 1/4096 units. */
s32 anim_passed_frame_mp(f32 *anim, f32 frame) {
    f32 current = moby_compute_anim_time();
    f32 speed = anim[0x48 / 4];
    s32 a;
    s32 b;
    s32 c;
    s32 res;

    b = (s32)(frame * 4096.0f + 0.5f);
    a = (s32)(current * 4096.0f + 0.5f);
    c = (s32)((current - speed * 0.5f) * 4096.0f + 0.5f);

    if (speed < 0.0f) {
        if (b >= a && b < c) {
            return 1;
        }
        return 0;
    }
    if (a >= b && c < b) {
        return 1;
    }
    return 0;
}
