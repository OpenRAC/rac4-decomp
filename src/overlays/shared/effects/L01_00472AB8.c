#include "common.h"
#include "names/game.h"

typedef struct {
    f32 lo;
    f32 hi;
} Range;

extern f32 rand_range(f32, f32);
extern Range D_00221960;
extern Range D_00221968;

/* Advances four phases in the moby's pvars by their rates. A phase that reaches 1 restarts at 0
   with a new random rate (per second, at 60 frames) and a new random value for a third array. */
void func_L01_00472AB8(u8 *moby) {
    f32 *rate;
    s32 i;

    rate = (f32 *)(*(u8 **)(moby + 0xAC) + 0x60);
    i = 3;
    do {
        i--;
        rate[-4] += rate[0];
        if (rate[-4] >= 1.0f) {
            rate[-4] = 0.0f;
            rate[0] = rand_range(D_00221960.lo, D_00221960.hi) * 0.016666668f;
            rate[-8] = rand_range(D_00221968.lo, D_00221968.hi);
        }
        rate++;
    } while (i >= 0);
}
