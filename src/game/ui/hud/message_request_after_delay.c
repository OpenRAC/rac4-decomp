/* cflags: */
/* C from the PAL source src/pal/game/ui/hud/message_request_after_delay.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct E_001F1480 {
    u16 count;
    u16 pad2;
    u32 unk4;
    u32 unk8;
} E_001F1480;

extern E_001F1480 message_records[];
extern u32 D_0021DA70;

extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);

/* Queues a message once more than the given time has passed since its record's time. The first
   call only stamps the record. */
s32 message_request_after_delay(s16 id, s16 record, u32 delay, s32 rank) {
    u32 last_time;

    last_time = message_records[record].unk4;
    if (last_time == 0) {
        if (last_time < D_0021DA70) {
            message_records[record].unk4 = D_0021DA70;
        }
        return 0;
    }
    if (delay < D_0021DA70 - last_time) {
        if (last_time < D_0021DA70) {
            message_records[record].unk4 = D_0021DA70;
        }
        return message_request(id, record, rank, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    return 0;
}
