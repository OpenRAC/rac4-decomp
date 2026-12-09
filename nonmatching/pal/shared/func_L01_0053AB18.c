/* cflags: @ee29-01 -O2 -G8 -Wa,-G0 */
/*
 * Masked match, 72 bytes. The local proposed weight-array bindings pass in
 * all 13 PAL placements; the tracked bindings fail in the 12 copies outside
 * Level 01.
 * Check: python3 tools/check_func.py --version pal func_L01_0053AB18 nonmatching/pal/shared/func_L01_0053AB18.c --diff
 */
/* PAL SCES_532.85, masked match across 13 copies.
 * The weight array needs per-level bindings for the 12 copies outside level 01.
 * The proposed address table reproduces both relocations in all 13 copies.
 *
 * Level  D_00230380  D_L01_00222B50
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
