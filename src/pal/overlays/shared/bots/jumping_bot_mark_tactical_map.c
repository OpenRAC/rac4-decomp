#include "pal/deferred_callback_queue.h"
#include "pal/station_shape.h"
#include "names/pal/levels.h"

void jumping_bot_mark_tactical_map(void *object, s32 mode)
{
    updateStationShape(object, mode);
}
