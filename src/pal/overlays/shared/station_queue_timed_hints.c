#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u16 station_timed_hint_record[];
extern u8 level_progress[];
extern s32 challenge_id_get_set_index(s32 id, s32 *value);
extern s32 message_request_pal(s16 a, s16 b, s16 c, s32 d, f32 x, f32 y, f32 z, f32 w);

/* Register the station effects when their progress row is enabled. */
void station_queue_timed_hints(u8 *object) {
    s32 slot;
    s32 count;
    u32 off;
    u8 *row;

    if (station_timed_hint_record[0] != 0) {
        return;
    }
    count = challenge_id_get_set_index(0x72, &slot);
    off = count * 12 + ((slot - 1) % 20) * 0x304;
    row = level_progress + off;
    if (row[9] == 0) {
        return;
    }
    message_request_pal(0x2AC0, 0x414, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    message_request_pal(0x2AC1, 0x415, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    message_request_pal(0x2AC2, 0x416, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    message_request_pal(0x2AC3, 0x417, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    message_request_pal(0x2AC4, 0x418, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    (void)object;
}
