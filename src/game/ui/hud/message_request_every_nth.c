#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct { u16 f0; u16 f2; u32 f4, f8; } Ent;
extern Ent message_records[];
extern s32 current_level;
extern u32 D_0021DA70;
extern s32 message_request(s16 id, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);
/* Queues a message when its record's count is a multiple of the given number; otherwise only
   counts the occasion and stamps the record. */
s32 message_request_every_nth(s16 id, s16 record, s32 interval, s32 rank) {
    s32 queued = 0;
    Ent *entry = &message_records[record];
    if (entry->f0 % interval == 0) {
        queued = message_request(id, record, rank, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    } else {
        u32 v;
        if (entry->f0 <= 0xFFFE) {
            entry->f0++;
        }
        v = D_0021DA70;
        if (entry->f4 < v) {
            entry->f4 = v;
        }
        entry->f8 = entry->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
    }
    return queued;
}
