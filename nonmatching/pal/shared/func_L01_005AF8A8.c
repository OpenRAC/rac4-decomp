/* SCES_532.85 near miss.
 * SIZE 136/120. Packed union lane extraction uses SQ/LWC1 transfers where retail uses MTC1.
 * Same sizes in all 12 PAL placements. Both retail JAL targets are the
 * resident copies of func_00454208 and func_004801E8. The packed parameter
 * types record the observed register widths.
 * Reproduce:
 * python3 tools/check_func.py --version pal func_L01_005AF8A8 nonmatching/pal/shared/func_L01_005AF8A8.c --diff
 */
#include "common.h"

typedef unsigned int PackedPosition __attribute__((mode(TI)));

typedef union {
    PackedPosition bits;
    f32 value;
} FloatWord;

typedef struct {
    u8 pad00[0x10];
    PackedPosition position;
} Object;

static inline f32 x_component(PackedPosition position)
{
    FloatWord word;
    word.bits = (PackedPosition)position;
    return word.value;
}

static inline f32 y_component(PackedPosition position)
{
    return x_component(__builtin_prot3w(position));
}

extern f32 func_00454208(f32, f32);
extern s32 func_004801E8(Object *, PackedPosition, s32, f32, f32);

/* Set the position and use the planar target offset to derive a heading. */
s32 func_L01_005AF8A8(Object *object, PackedPosition position, PackedPosition target, f32 amount)
{
    f32 ty = y_component(target);
    f32 tx = x_component(target);
    PackedPosition origin = object->position;
    f32 oy = y_component(origin);
    f32 ox = x_component(origin);
    f32 angle = func_00454208(tx - ox, ty - oy);

    return func_004801E8(object, position, 1, amount, angle);
}
