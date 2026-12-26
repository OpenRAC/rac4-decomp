#include "common.h"
#include "names/level_11.h"
#include "names/levels.h"

extern u8 *moby_array_l11;

void func_L00_005DD4A0(void *object);

/* Copies the state byte and the word at +0x60 from the moby whose index is in the private data;
   deletes itself when the index is -1. */
void moby_mirror_linked_state(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 index = *(s32 *)vars;

    if (index == -1) {
        func_L00_005DD4A0(moby);
    } else {
        u8 *source = moby_array_l11 + ((u32)index << 8);

        *((u8 *)moby + 0x20) = source[0x20];
        *(s32 *)((u8 *)moby + 0x60) =
            *(s32 *)(source + 0x60);
    }
}
