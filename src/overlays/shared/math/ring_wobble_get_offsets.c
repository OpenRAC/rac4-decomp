#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 math_ease_cosine(f32 value);

/* Result of the VU0 micro program at 0xC88 for x (in and out through $vf15) */
static __inline__ f32 vu0_mp_c88(f32 x)
{
    vu0_q r;

    __asm__("qmtc2.ni %0, $vf15\n\tvcallms 0xC88\n\tqmfc2.i %0, $vf15" : "=r"(r) : "0"(x) : "vf15");
    return vec_x(r);
}

/* Two oscillating values for step: *a from `math_ease_cosine`, *b from the micro program, scaled by the low bit of flags. */
void ring_wobble_get_offsets(f32 *a, f32 *b, s32 step, s32 flags)
{
    f32 t = (f32)step * 0.25f;
    f32 c = math_ease_cosine(t);
    f32 s = vu0_mp_c88(t * 1.5707964f) * 0.5f;

    if (flags & 1) {
        *a = c * -2.0f;
        *b = s * 0.6f;
    } else {
        *a = c * -3.0f;
        *b = s;
    }
}
