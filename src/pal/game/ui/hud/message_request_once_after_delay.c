#include "common.h"
#include "pal/record_001F1480.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

/* For a message never shown, queues it once the given time has passed since its record was
   stamped. */
s32 message_request_once_after_delay(s16 arg0, s16 arg1, u32 arg2, s32 arg3)
{
    s32 value;

    if (message_records[arg1].f0 != 0)
        value = 0;
    else
        value = message_request_after_delay(arg0, arg1, arg2, arg3);
    return value;
}
