/* cflags: @ee29-01 -O2 -G0 -Wa,-G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 7/72 (3 words differ). Two global LUI instructions and the index shift are reordered in all 13 PAL
 * placements.
 * Resets the weight and interpolation value, then stores the reciprocal of the duration. Both DIV spacing
 * NOPs are present under the documented EE29-01 profile. All 26 positional relocation checks see reordered
 * instructions. Independently decoded retail pairs confirm both data addresses at each placement.
 * Run python3 tools/check_func.py --version pal func_L01_0053AB18
 * nonmatching/pal/shared/func_L01_0053AB18.c --diff from the official clone.
 *
 * Level  D_00230380  D_00222B50
 * 01  00230380  00222B50
 * 02  0022CF00  002225D0
 * 04  0022CE80  00222550
 * 05  0022D2C0  00222950
 * 06  0022CD00  002223D0
 * 07  0022CCC0  002223D0
 * 08  0022CD40  00222450
 * 10  0022D040  002226D0
 * 11  0022CDC0  002224D0
 * 13  0022D040  002226D0
 * 14  0022CF00  002225D0
 * 15  0022CE80  002224D0
 * 41  0022CEC0  002225D0
 */
#include "common.h"

typedef struct {
    u8 pad00[0x128];
    f32 f128;
    f32 f12C;
    u8 pad130[0x340];
} Player;

/* Reset the per-player interpolation and set its rate. */
extern Player D_00230380[];
extern f32 D_00222B50[];

void func_L01_0053AB18(s32 player, f32 duration)
{
    Player *state = &D_00230380[player];
    f32 *weight = &D_00222B50[player];
    f32 rate = 1.0f / duration;

    *weight = 1.0f;
    state->f12C = 0.0f;
    state->f128 = rate;
}
