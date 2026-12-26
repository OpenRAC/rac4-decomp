/* cflags: -ffast-math */
#include "common.h"
#include "names/levels.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern f32 func_L01_0055D828(f32, f32);
extern f32 func_L01_0055D658(f32);
extern f32 func_L01_0055D640(f32);

/* Advances three phase angles and writes a hovering height offset and two small tilt angles,
   faded in over one second. */
void carrier_hover_offsets(u8 *moby, u8 *vars, f32 *lift, f32 *pitch, f32 *roll) {
    f32 a;
    f32 k;
    f32 s;
    f32 b;
    f32 d;

    if (*(f32 *)(vars + 0x1AC) < 1.0f) {
        *(f32 *)(vars + 0x1AC) = MIN(*(f32 *)(vars + 0x1AC) + 0.016666668f, 1.0f);
    }
    k = 0.02f;
    a = func_L01_0055D828(*(f32 *)(vars + 0x1A0), 0.043633234f);
    *(f32 *)(vars + 0x1A0) = a;
    b = func_L01_0055D658(a) * 0.3f;
    b = b * *(f32 *)(vars + 0x1AC);
    *lift = b;
    s = func_L01_0055D658(*(f32 *)(vars + 0x1A4)) * k * func_L01_0055D658(*(f32 *)(vars + 0x1A8)) * 1.5f;
    *pitch = s * *(f32 *)(vars + 0x1AC);
    *roll = func_L01_0055D658(*(f32 *)(vars + 0x1A4)) * k * func_L01_0055D640(*(f32 *)(vars + 0x1A8)) * *(f32 *)(vars + 0x1AC);
    *(f32 *)(vars + 0x1A4) = func_L01_0055D828(*(f32 *)(vars + 0x1A4), 0.014544412f);
    *(f32 *)(vars + 0x1A8) = func_L01_0055D828(*(f32 *)(vars + 0x1A8), 0.036361028f);
    d = func_L01_0055D658(*(f32 *)(vars + 0x1A0) + 2.0f) * 0.03f;
    d = d * *(f32 *)(vars + 0x1AC);
    *roll = *roll + d;
}
