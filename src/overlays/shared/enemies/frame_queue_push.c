#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern s32 func_L00_005F13D8(void);
extern s32 frame_queue_pending_count;
extern s32 frame_queue_pending_keys[];
extern s32 frame_queue_pending_values[];

// Record a pair of values while the pending list has capacity.
void frame_queue_push(s32 arg0) {
    s32 value = func_L00_005F13D8();
    s32 index = frame_queue_pending_count;
    if (index < 0x40) {
        frame_queue_pending_keys[index] = arg0;
        frame_queue_pending_values[index] = value;
        frame_queue_pending_count = index + 1;
    }
}
