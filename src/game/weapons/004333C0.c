/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game_data.h"

extern s32 is_online_game;

typedef struct Vars {
    u8 _p0[0x18];
    f32 f18;
    f32 f1C;
} Vars;

typedef struct Type1 {
    u8 _p0[0xAC];
    Vars *fAC;
    u8 _pB0[0xC0 - 0xB0];
    vu0_q fC0[3];
} Type1;



/* Grows the object's matrix rows 1 and 2 up to a size that depends on the mode. */
void func_004333C0(Type1 *moby)
{
    f32 max_height;
    f32 max_width;
    Vars *pvars;
    vu0_q *m;
    vu0_q *n;

    pvars = moby->fAC;
    max_height = 1.6f;
    if (is_online_game == 1) {
        max_height = 1.2f;
    }
    max_width = 3.5f;
    if (is_online_game == 1) {
        max_width = 2.2f;
    }

    if (pvars->f1C < max_height) {
        pvars->f1C += 0.1f;
    } else {
        pvars->f1C = max_height;
    }
    if (pvars->f18 < max_width) {
        if (pvars->f1C == max_height) {
            pvars->f18 += 0.25f;
        }
    } else {
        pvars->f18 = max_width;
    }
    m = moby->fC0;
    m[1] = vu0_resize_copy(m[1], pvars->f18);
    n = moby->fC0;
    n[2] = vu0_resize_copy(n[2], pvars->f1C);
}
