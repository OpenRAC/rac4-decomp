#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *moby_array;
extern void moby_picker_reset(void *);

// Call the +8 method of the object at linked +0x80 with the `moby_array` entry of
// the selected slot (+0x86); when it returns something, run `moby_picker_reset`
// and return it. Null when there is no owner or a negative slot.
void *moby_picker_rearm_chosen(void *object) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);
    u8 *entry;
    void *result;
    s16 index;
    u8 *callback_owner = *(u8 **)(linked + 0x80);
    if (callback_owner == 0) return 0;
    index = *(s16 *)(linked + 0x86);
    if (index < 0) return 0;
    entry = linked + ((s32)index << 3);
    result = ((void *(*)(void *))( *(u32 **)(callback_owner + 8) ))(moby_array + (*(u32 *)entry << 8));
    if (result != 0) moby_picker_reset(object);
    return result;
}
