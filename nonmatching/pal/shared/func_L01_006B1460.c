/* Not matching yet. BYTES 17/52 (5 words differ).
 * Differing instruction offsets include 0x4, 0x8, 0xC, 0x10 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L01_006B1460 nonmatching/pal/shared/func_L01_006B1460.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x1A0];
    u32 mask;
} ControllerInput;

void func_L01_006B1460(u8 *player, s32 index)
{
    u8 *entry = player + index * 0x50;
    u32 mask = *(u32 *)(entry + 0x2300);

    if (mask & (*(ControllerInput **)(player + 0x2F00))->mask)
        entry[0x22F8] = 1;
    else
        entry[0x22F8] = 0;
}
