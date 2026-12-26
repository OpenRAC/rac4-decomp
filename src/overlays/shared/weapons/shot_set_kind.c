#include "common.h"
#include "names/levels.h"

/* Sets the kind of a shot if it is below 7; kind 2 also sets flag 0x80000. */
void shot_set_kind(u8 *shot, s32 kind)
{
    if ((u32)kind < 7) {
        u8 *vars = *(u8 **)(shot + 0xAC);

        vars[0x4B] = kind;
        if (kind == 2) {
            *(u32 *)(vars + 0x28) |= 0x80000;
        }
    }
}
