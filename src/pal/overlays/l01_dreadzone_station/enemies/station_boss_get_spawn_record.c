#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xAC];
    u8 *data;
} Object;

u8 *station_boss_get_spawn_record(Object *object)
{
    return object->data + 0x5B0;
}
