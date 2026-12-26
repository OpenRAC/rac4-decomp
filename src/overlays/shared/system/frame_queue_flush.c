/* cflags: -fno-strength-reduce */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern s32 frame_queue_flushed_count;
extern s32 frame_queue_pending_count;
extern s32 frame_queue_last_frame;
extern s32 frame_queue_flushed_keys[];
extern s32 frame_queue_pending_keys[];

/* Once per frame, copies the entries queued in `frame_queue_pending_keys` to `frame_queue_flushed_keys`, sets the current count
   and empties the queue. */
void frame_queue_flush(void) {
    s32 frame = game_frame_count;
    s32 pending_count;
    s32 i;

    if (frame != frame_queue_last_frame) {
        pending_count = frame_queue_pending_count;
        frame_queue_last_frame = frame;
        frame_queue_flushed_count = 0;
        if (pending_count > 0) {
            s32 left = pending_count;
            i = 0;
            do {
                frame_queue_flushed_keys[i] = frame_queue_pending_keys[i];
                i++;
                left--;
            } while (left != 0);
            frame_queue_flushed_count = i;
        }
        frame_queue_pending_count = 0;
    }
}
