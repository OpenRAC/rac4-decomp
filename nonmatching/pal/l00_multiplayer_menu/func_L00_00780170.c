/* PAL SCES_532.85 near miss.
 * SIZE ours 164 / disc 172. Only two NOPs immediately before div.s remain missing. Both call relocations
 * match.
 * Computes the weighted mean of five values, with weights logf(count + 10). The updated pointer-add operands
 * agree. A diagnostic comparison omitting only the two retail NOPs at 007801E8 and 007801EC matches every
 * resulting word. The normal verdict still reports the size difference.
 * Run python3 tools/check_func.py --version pal func_L00_00780170
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00780170.c --diff.
 */
#include "common.h"

extern s32 func_L00_00780118(s32 index);
extern f32 func_001364F0(f32);

s32 func_L00_00780170(const s32 *stats)
{
    f32 weighted = 0.0f;
    f32 weights = weighted;
    s32 index = 0;

    do {
        const s32 *pair = (const s32 *)((func_L00_00780118(index) << 2) + (u32)stats);
        f32 weight = func_001364F0((f32)(pair[1] + 10));
        weights += weight;
        weighted += (f32)pair[0] * weight;
        ++index;
    } while (index < 5);

    return (s32)(weighted / weights);
}
