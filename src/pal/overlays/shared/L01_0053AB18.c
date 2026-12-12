/* cflags: @ee29-01 -O2 -G8 -Wa,-G0 */
#include "common.h"

typedef struct {
    u8 pad00[0x128];
    f32 f128;
    f32 f12C;
    u8 pad130[0x340];
} Player;

/* Reset the per-player interpolation and set its rate. */
extern u8 D_00230380[];
extern f32 D_L01_00222B50[2];

void func_L01_0053AB18(s32 player, f32 duration)
{
    Player *state = (Player *)(D_00230380 + player * (s32)sizeof(Player));
    f32 *weight = &D_L01_00222B50[player];
    f32 rate = 1.0f / duration;

    *weight = 1.0f;
    state->f12C = 0.0f;
    state->f128 = rate;
}
