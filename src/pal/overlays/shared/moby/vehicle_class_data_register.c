#include "pal/l01_0046DD08.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 *vehicle_class_data[];

/* Register the returned record in the index table and return its index. */
s32 vehicle_class_data_register(s32 id)
{
    s32 *record = class_vtable_get(id, 6, 0xD0);
    s32 index = *record;
    vehicle_class_data[index] = record;
    return index;
}
