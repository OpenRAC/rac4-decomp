/* Not matching yet: BYTES 163/680 (54 words differ) (tools/try_func.py func_L02_003C6110 --diff). Not part of the build. */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 amplitude;
    f32 angle;
    f32 length;
    f32 phase;
    f32 x;
    f32 y;
    f32 speed;
} Wave;

extern Wave D_0038CED0[];
extern f32 D_00223570;
extern f32 *D_00223578;
extern f32 func_L02_003C57C8(f32);

/* Stores the cosine and the sine of an angle, in this order. The resident VU0 program takes and returns them in $vf15. */
static __inline__ void cos_sin(f32 *result, f32 angle) {
    s32 word = *(s32 *)&angle;
    vu0_q pair;

    __asm__("qmtc2.ni %1, $vf15" : "=r"(pair) : "r"(word));
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "r"(pair) : "vf15");
    result[1] = vec_x(__builtin_prot3w(pair));
    result[0] = vec_x(pair);
}

/* Fills the eight-wide table with the height, slope and direction terms of the eight waves for three points and a time. */
void func_L02_003C6110(f32 *point, f32 *across, f32 *along, f32 time) {
    s32 i;

    for (i = 0; i < 8; i++) {
        f32 pair[2];
        f32 heightCos, heightSin, acrossCos, acrossSin, alongCos, alongSin, stepCos, stepSin;
        f32 amplitude = D_0038CED0[i].amplitude;
        f32 x = D_0038CED0[i].x;
        f32 y = D_0038CED0[i].y;
        f32 phase = D_0038CED0[i].phase;
        f32 speed = D_0038CED0[i].speed;

        cos_sin(pair, func_L02_003C57C8(x * point[0] + y * point[1] + speed * time + phase));
        heightSin = pair[1] * amplitude;
        heightCos = pair[0] * amplitude;
        cos_sin(pair, func_L02_003C57C8(x * across[0] + y * across[1]));
        acrossSin = pair[1];
        acrossCos = pair[0];
        cos_sin(pair, func_L02_003C57C8(x * along[0] + y * along[1]));
        alongSin = pair[1];
        alongCos = pair[0];
        cos_sin(pair, func_L02_003C57C8(D_00223570 * (x * across[0] + y * across[1])));
        stepSin = pair[1];
        stepCos = pair[0];
        D_00223578[i] = heightSin;
        D_00223578[i + 8] = heightCos;
        D_00223578[i + 16] = acrossSin;
        D_00223578[i + 24] = acrossCos;
        D_00223578[i + 32] = alongSin;
        D_00223578[i + 40] = alongCos;
        D_00223578[i + 48] = -x;
        D_00223578[i + 56] = -y;
        D_00223578[i + 116] = stepSin;
        D_00223578[i + 124] = stepCos;
    }
}
