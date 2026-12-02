/* PAL SCES_532.85 near miss.
 * SIZE ours 120 / disc 128 in all 13 placements. The loop clears the
 * interpolation rate and decrements each player's weight. The count pointer
 * stays in a2, and the slot store uses +0x128 from the canonical base.
 * Retail first forms base + 0x60, then adds 0xC8 before the loop.
 * Independently decoded all three data bindings on every placement.
 * The positional audit reports two displaced relocation pairs per level.
 * D_0021DE2C is the same at every placement.
 *
 * Level  Function  D_00230380  D_00222B50
 * 01     0054FCC0  00230380  00222B50
 * 02     00502500  0022CF00  002225D0
 * 04     00502710  0022CE80  00222550
 * 05     00526818  0022D2C0  00222950
 * 06     004FA0D0  0022CD00  002223D0
 * 07     004EB310  0022CCC0  002223D0
 * 08     00503490  0022CD40  00222450
 * 10     0050E3D0  0022D040  002226D0
 * 11     004FAD50  0022CDC0  002224D0
 * 13     00514C60  0022D040  002226D0
 * 14     0050D458  0022CF00  002225D0
 * 15     0051F618  0022CE80  002224D0
 * 41     004C9070  0022CEC0  002225D0
 *
 * Run python3 tools/check_func.py --version pal func_L01_0054FCC0
 * nonmatching/pal/shared/func_L01_0054FCC0.c --diff.
 */
#include "pal/player_effect.h"

typedef struct {
    u8 pad000[0x128];
    f32 interpolationRate;
    u8 pad12C[0x344];
} PalPlayerInterpolationSlot;

extern s32 *D_0021DE2C;
extern f32 D_00222B50[];

s32 func_L01_0054FCC0(f32 decrement)
{
    s32 *count = D_0021DE2C;
    s32 finished = 1;
    s32 index = 0;
    if (index < *count) {
        PalPlayerInterpolationSlot *slot = (PalPlayerInterpolationSlot *)D_00230380;
        f32 *weight = D_00222B50;

        do {
            f32 remaining = *weight - decrement;
            slot->interpolationRate = 0.0f;
            *weight = remaining;
            if (remaining <= 0.0f)
                *weight = 0.0f;
            else
                finished = 0;
            ++weight;
            ++slot;
        } while (++index < *count);
    }
    return finished;
}
