/* Not matched: PAL SCES_532.85.
 * BYTES 22/136 (8 words differ) with the default SN profile.
 * The 0.1f materialization and branch/delay-slot scheduling differ.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_005270B0 nonmatching/pal/shared/func_L01_005270B0.c --diff.
 */
#include "common.h"

typedef struct {
    u8 pad00[0x100];
    f32 first_x;
    f32 first_y;
    f32 second_x;
    f32 second_y;
    u8 pad110[0x90];
    s32 flags;
} PlayerInputState;

extern void *func_00510BE8(s32 index);
extern f32 fabsf(f32 value);

s32 func_L01_005270B0(void *object)
{
    s32 index = *(s32 *)((u8 *)object + 0x94);
    u8 *player = func_00510BE8(index);
    PlayerInputState *input = *(PlayerInputState **)(player + 0x2F00);
    s32 result;

    if (input->flags & ~0x800) {
        return 1;
    }
    if (fabsf(input->first_x) + fabsf(input->first_y) > 0.1f) {
        return 1;
    }
    result = 1;
    if (!(fabsf(input->second_x) + fabsf(input->second_y) > 0.1f)) {
        result = 0;
    }
    return result;
}
