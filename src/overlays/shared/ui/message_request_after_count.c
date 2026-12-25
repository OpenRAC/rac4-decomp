#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct E_001F1480 {
    u16 count;
    u16 pad2;
    u32 unk4;
    u32 unk8;
} E_001F1480;

extern E_001F1480 message_records[];
extern u32 D_0021DA70;
extern s32 current_level;

extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);

/* While the message's count is below `count`, only records the request (count, time and level
   bit); from then on it queues the message. Returns 0 when only recorded. */
s32 message_request_after_count(s16 message_id, s16 record_index, s32 count, s32 arg3) {
    E_001F1480 *record;
    u32 v;

    record = &message_records[record_index];
    if (record->count >= count) {
        return message_request(message_id, record_index, arg3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    if (record->count <= 0xFFFE) {
        record->count++;
    }
    v = D_0021DA70;
    if (record->unk4 < v) {
        record->unk4 = v;
    }
    record->unk8 = record->unk8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
    return 0;
}
