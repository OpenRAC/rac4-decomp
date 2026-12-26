#include "common.h"
#include "names/levels.h"
extern s32 walker_is_wreck_sinking(const u8 *object);

/* Clears the word at +0x3C of `context`, then returns true when `walker_is_wreck_sinking` is false for
   the object and the moby at +0xB8 is in state 6. */
s32 walker_can_drive(const u8 *object, u8 *context)
{
    *(u32 *)(context + 0x3C) = 0;
    if (walker_is_wreck_sinking(object))
        return 0;
    return (*(const u8 *const *)(object + 0xB8))[0x20] == 6;
}
