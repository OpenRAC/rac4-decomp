#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern s32 D_357D68[];
extern void target_list_keep_nearest(s32 *table, const void *target);

s32 weapon9_lob_last_list_frame = 0;

/* Keeps the nearest mobys on the list of thrown mobys, at most once per frame, and tolerates the frame counter
   going back. */
void weapon9_lob_list_keep_nearest_per_frame(const void *target)
{
    s32 frame = game_frame_count;

    if ((s32)((u32)frame + 3U) < weapon9_lob_last_list_frame) {
        weapon9_lob_last_list_frame = frame;
    }
    if (weapon9_lob_last_list_frame < frame) {
        weapon9_lob_last_list_frame = frame;
        target_list_keep_nearest(D_357D68, target);
    }
}
