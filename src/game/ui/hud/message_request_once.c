#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct { u16 shown_count; u16 f2; u32 f4, f8; } MessageRecord;
extern MessageRecord message_records[];
extern s32 message_request(s16 id, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);
/* Queues a message only if its record says it has never been shown. */
s32 message_request_once(s16 id, s16 record, s32 rank) {
    if (message_records[record].shown_count == 0) {
        return message_request(id, record, rank, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    return 0;
}
