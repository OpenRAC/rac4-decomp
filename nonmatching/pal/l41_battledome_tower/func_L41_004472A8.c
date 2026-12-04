/* Not matching yet. SIZE ours 96 / disc 104.
 * Reproduce with
 * python tools/check_func.py --version pal func_L41_004472A8 nonmatching/pal/l41_battledome_tower/func_L41_004472A8.c --diff
 */
#include "common.h"
#include "pal/table_003982C8.h"

/* Changes the descriptor and resets the associated counter. */
void func_L41_004472A8(void *object, s32 descriptor)
{
    u32 index;
    u8 *state = *(u8 **)((u8 *)object + 0xAC);
    if (state[0x74] != descriptor) {
        state[0x74] = (u8)descriptor;
        *(s32 *)(state + 0x7C) = 0;
        descriptor &= 0xFF;
        index = (u32)descriptor;
        *(s32 *)(state + 8) = D_003982C8[index].a;
        *(s32 *)(state + 0xC) = D_003982C8[index].b;
        *(u16 *)((u8 *)object + 0x36) =
            (u16)((*(u16 *)((u8 *)object + 0x36) & 0x87FF) | (index << 11));
    }
}
