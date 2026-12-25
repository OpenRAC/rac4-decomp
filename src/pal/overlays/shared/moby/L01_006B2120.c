#include "pal/l01_0046DD08.h"
#include "names/pal/game.h"

extern s32 *D_L01_0037F428[];

/* Register the returned record in the index table and return its index. */
s32 func_L01_006B2120(s32 id)
{
    s32 *record = class_vtable_get(id, 6, 0xD0);
    s32 index = *record;
    D_L01_0037F428[index] = record;
    return index;
}
