#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct { u16 shown_count, f2; u32 last_time, f8; } MessageRecord;
extern MessageRecord message_records[];
extern s32 message_request_after_delay(s16, s16, u32, s32);

/* For a message never shown, queues it once the given time has passed since its record was
   stamped. */
s32 message_request_once_after_delay(s16 id, s16 record, u32 delay, s32 rank)
{
    if (message_records[record].shown_count == 0) {
        return message_request_after_delay(id, record, delay, rank);
    }
    return 0;
}
