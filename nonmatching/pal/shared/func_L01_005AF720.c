/* SCES_532.85 near miss.
 * SIZE 96/104. Packed field extraction spills to SQ/LWC1 in place of retail's PROT3W/MTC1.
 * Same sizes in all 11 PAL placements. Both retail targets are the resident
 * copies of func_00454208 and func_004801E8. Mode is 0.
 * Reproduce:
 * python3 tools/check_func.py --version pal func_L01_005AF720 nonmatching/pal/shared/func_L01_005AF720.c --diff
 */
#include "pal/effect_0041B550.h"

typedef union {
    PalEffectQuad packed;
    f32 coordinate[4];
} PackedPosition;

extern f32 func_00454208(f32 dx, f32 dy);
extern s32 func_004801E8(u8 *object, PalEffectQuad origin, s32 mode, f32 pitch, f32 yaw);

static inline s32 turn_toward(u8 *object, PalEffectQuad target, s32 mode)
{
    PackedPosition point;
    PackedPosition origin;
    f32 angle;

    point.packed = target;
    origin.packed = *(PalEffectQuad *)(object + 0x10);
    angle = func_00454208(point.coordinate[0] - origin.coordinate[0],
                         point.coordinate[1] - origin.coordinate[1]);
    return func_004801E8(object, origin.packed, mode, 0.0f, angle);
}

s32 func_L01_005AF720(u8 *object, PalEffectQuad target)
{
    return turn_toward(object, target, 0);
}
