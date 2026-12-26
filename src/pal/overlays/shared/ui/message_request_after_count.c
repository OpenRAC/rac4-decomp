#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct CountedMessageRecord {
    u16 count;
    u16 pad2;
    u32 last_time;
    u32 level_mask;
} CountedMessageRecord;

extern CountedMessageRecord message_records[];
extern u32 play_time_frames;
extern s32 current_level;

extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);

/* While the message's count is below `count`, only records the request (count, time and level
   bit); from then on it queues the message. Returns 0 when only recorded. */
s32 message_request_after_count(s16 message_id, s16 record_index, s32 count, s32 arg3) {
    CountedMessageRecord *record;
    u32 v;

    record = &message_records[record_index];
    if (record->count >= count) {
        return message_request_pal(message_id, record_index, arg3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    if (record->count <= 0xFFFE) {
        record->count++;
    }
    v = play_time_frames;
    if (record->last_time < v) {
        record->last_time = v;
    }
    record->level_mask = record->level_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
    return 0;
}
