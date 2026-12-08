/* Not matching yet. BYTES 21/112 (13 words differ).
 * The descriptor table and level-specific token bindings agree. Load and store scheduling differ.
 * Reproduce with
 * python tools/check_func.py --version pal func_L41_004474B0 nonmatching/pal/l41_battledome_tower/func_L41_004474B0.c --diff
 */
#include "common.h"
#include "pal/table_003982C8.h"

extern s32 D_L41_00220568;

/* Initializes an object's descriptor state. */
void func_L41_004474B0(void *object)
{
    u8 *state = *(u8 **)((u8 *)object + 0xAC);
    Pair003982C8 *table = D_003982C8;
    s32 saved = D_L41_00220568;
    s32 b;

    *(s32 *)(state + 0) = 0;
    *(s32 *)(state + 4) = 0;
    *(s32 *)(state + 8) = table[10].a;
    b = table[10].b;
    state[0x74] = 10;
    *(s32 *)(state + 0xC) = b;
    *(s32 *)(state + 0x78) = 30;
    *(s32 *)(state + 0x80) = -1;
    *(s32 *)(state + 0x8C) = saved;
    *(s32 *)(state + 0x88) = 0;
    *(s32 *)(state + 0x10) = 0;
    *(s32 *)(state + 0x14) = 0;
    *(s32 *)(state + 0x18) = 0;
    *(s32 *)(state + 0x1C) = 0;
    *(s32 *)(state + 0x70) = -1;
    *(s32 *)(state + 0x7C) = 0;
    *(s32 *)(state + 0x84) = 0;
    *(u16 *)(state + 0x76) = 0;
}
