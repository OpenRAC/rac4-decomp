/* PAL SCES_532.85 near miss.
 * BYTES 12/68 (4 words differ). The absolute-value sequence and final pointer-store schedule differ in every
 * PAL placement.
 * Steps the integer toward its target and returns the remaining distance as a float. The simpler plain C body
 * preserves the prior 68-byte object, and the L15 caller confirms the f32 result. All 13 retail bodies are
 * identical and need no relocations.
 * Run python3 tools/check_func.py --version pal func_L01_00598DF8
 * nonmatching/pal/shared/func_L01_00598DF8.c --diff from the official clone.
 */
#include "common.h"

/* Step the current value toward the target and return the remaining distance. */
f32 func_L01_00598DF8(s32 *current, s32 target, s32 step)
{
    s32 value = *current;
    s32 minimum = -step;
    s32 delta = target - value;
    s32 remaining;

    if (delta > step)
        delta = step;
    if (delta < minimum)
        delta = minimum;

    value += delta;
    remaining = target - value;
    *current = value;

    if (remaining <= 0)
        remaining = -remaining;
    return (f32)remaining;
}
