#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 D_357D68[];
extern s32 game_frame_count;
extern void target_list_keep_nearest(s32 *, s32);

/* Defined in this file: retail reaches it through $gp outside a delay slot. */
s32 weapon9_lob_last_list_frame = 0;

/* Keeps the nearest mobys on the list of thrown mobys, at most once per frame, and tolerates the frame counter
   going back. */
void weapon9_lob_list_keep_nearest_per_frame(s32 value) {
    s32 frame;

    frame = game_frame_count;
    if (frame + 3 < weapon9_lob_last_list_frame) {
        weapon9_lob_last_list_frame = frame;
    }
    if (weapon9_lob_last_list_frame < frame) {
        weapon9_lob_last_list_frame = frame;
        target_list_keep_nearest(D_357D68, value);
    }
}
