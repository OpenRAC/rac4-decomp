/* Not matching yet. BYTES 9/20 (3 words differ).
 * Differing instruction offsets include 0x0, 0x4, 0x8.
 * Reproduce with
 * python tools/check_func.py --version pal func_L04_004A0D98 nonmatching/pal/shared/func_L04_004A0D98.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad[0x18];
    f32 f18;
} Type1;

f32 func_L04_004A0D98(Type1 *a0)
{
    return a0->f18 - 0.5f;
}
