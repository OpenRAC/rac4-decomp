#include "pal/deferred_callback_queue.h"
#include "pal/station_shape.h"
#include "names/pal/levels.h"

void combat_bot_tactical_map_paint(void *object, s32 mode)
{
    updateStationShape(object, mode);
}
