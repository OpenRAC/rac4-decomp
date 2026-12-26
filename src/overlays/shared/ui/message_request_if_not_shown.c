/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct { s32 a, b, level_bits; } MessageRecord;
extern MessageRecord message_records[];
extern s32 message_request(s16 id, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);
/* Requests a message unless its record is already marked as shown (top bit of its level bits). */
s32 message_request_if_not_shown(s16 message_id, s16 record_index, s32 c) {
    if (message_records[(s16)record_index].level_bits < 0) return 0;
    return message_request(message_id, record_index, c, 0, 0.0f, 1.0f, 0.0f, 64.0f);
}
