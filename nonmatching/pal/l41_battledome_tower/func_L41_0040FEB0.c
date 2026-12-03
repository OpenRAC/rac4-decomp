/* PAL SCES_532.85 near miss. SIZE 160/164.
 * The last nonzero slot selects the numerator. The default result is 1.0f.
 * The GP load resolves to D_0021E078. The branch and return layout differ.
 * Reproduce with
 * python tools/check_func.py --version pal func_L41_0040FEB0 nonmatching/pal/l41_battledome_tower/func_L41_0040FEB0.c --diff
 */
#include "common.h"
#include "pal/mask_state.h"

typedef struct {
    u8 pad00[0x26];
    u8 f26[10];
    u8 f30[10];
    u8 f3A[10];
} Type1;

typedef struct {
    u8 pad00[0xAC];
    Type1 *state;
} Type2;

f32 func_L41_0040FEB0(Type2 *obj, u32 index)
{
    Type1 *state = obj->state;
    s32 n = -1;
    u8 *mode;
    u8 v;

    if (index >= 10)
        return 1.0f;
    v = state->f26[index];
    if (v != 0)
        n = v;
    v = state->f30[index];
    if (v != 0)
        n = v + 2;
    v = state->f3A[index];
    if (v != 0)
        n = v + 6;
    if (n != -1) {
        mode = D_0021E078;
        if (mode[0x4B] != 0)
            return (f32)mode[0x4B + n] / (f32)mode[0x4B];
    }
    return 1.0f;
}
