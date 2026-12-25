#include "common.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern s32 D_357D68[];
extern void func_L01_006402E0(s32 *table, const void *target);

s32 D_L01_002219D8 = 0;

/* Calls a routine with arg0 at most once per frame, and tolerates the frame counter going back. */
void func_L01_004700C0(const void *target)
{
    s32 frame = game_frame_count;

    if ((s32)((u32)frame + 3U) < D_L01_002219D8) {
        D_L01_002219D8 = frame;
    }
    if (D_L01_002219D8 < frame) {
        D_L01_002219D8 = frame;
        func_L01_006402E0(D_357D68, target);
    }
}
