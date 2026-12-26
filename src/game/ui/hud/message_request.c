#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 message_is_pending(s16);
extern void message_queue_insert(s16, s16, s16, s32, f32, f32, f32, f32);
extern s16 message_queue_count[];

/* Queues a message unless its id is -1, already active, or the queue is full (16). Returns 1
   when queued. */
s32 message_request(s16 id, s16 record, s16 rank, s32 source, f32 x, f32 y, f32 near_dist, f32 far_dist)
{
    if (!message_is_pending(id)) {
        if (id != -1 && message_queue_count[0] < 16) {
            message_queue_insert(id, record, rank, source, x, y, near_dist, far_dist);
            return 1;
        }
        return 0;
    }
    return 0;
}
