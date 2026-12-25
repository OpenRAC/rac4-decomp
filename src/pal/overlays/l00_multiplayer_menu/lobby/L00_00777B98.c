#include "common.h"

void func_L00_00778508(void *object, void *queue);

/* Resets the city list's flags and ids and empties its queue. */
void func_L00_00777B98(void *cities) {
    (*(s8 *)((s8 *)(cities) + (0))) = 0;
    (*(s32 *)((s8 *)(cities) + (4))) = -1;
    (*(s32 *)((s8 *)(cities) + (8))) = -1;
    (*(s8 *)((s8 *)(cities) + (0xC))) = 0;
    (*(s8 *)((s8 *)(cities) + (0xD))) = 0;
    func_L00_00778508((*(void **)((s8 *)(cities) + (0x20))), (u8 *)cities + 0x14);
}
