#include "common.h"
#include "names/game.h"

extern s32 func_0045D888(s16);
extern void func_0045E3D0(s16, s16, s16, s32, f32, f32, f32, f32);
extern s16 D_0023F2AC[];

/* Queues a message unless its id is -1, already active, or the queue is full (16). Returns 1
   when queued. */
s32 message_request(s16 id, s16 record, s16 rank, s32 source, f32 x, f32 y, f32 near_dist, f32 far_dist)
{
    if (!func_0045D888(id)) {
        if (id != -1 && D_0023F2AC[0] < 16) {
            func_0045E3D0(id, record, rank, source, x, y, near_dist, far_dist);
            return 1;
        }
        return 0;
    }
    return 0;
}
