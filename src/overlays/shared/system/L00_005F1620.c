/* cflags: -fno-strength-reduce */
#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern s32 D_0021E724;
extern s32 D_0021E728;
extern s32 frame_queue_last_frame;
extern s32 D_002443C0[];
extern s32 D_002444C0[];

/* Once per frame, copies the entries queued in D_002444C0 to D_002443C0, sets the current count
   and empties the queue. */
void func_L00_005F1620(void) {
    s32 frame = game_frame_count;
    s32 pending_count;
    s32 i;

    if (frame != frame_queue_last_frame) {
        pending_count = D_0021E728;
        frame_queue_last_frame = frame;
        D_0021E724 = 0;
        if (pending_count > 0) {
            s32 left = pending_count;
            i = 0;
            do {
                D_002443C0[i] = D_002444C0[i];
                i++;
                left--;
            } while (left != 0);
            D_0021E724 = i;
        }
        D_0021E728 = 0;
    }
}
