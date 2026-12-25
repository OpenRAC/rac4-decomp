#include "common.h"
#include "names/resident_data.h"

extern s32 D_357D68[];
extern s32 game_frame_count;
extern void func_L01_0063B1E8(s32 *, s32);

/* Defined in this file: retail reaches it through $gp outside a delay slot. */
s32 D_00221928 = 0;

/* Calls a routine with value at most once per frame, and tolerates the frame counter going back. */
void func_L01_0046EC68(s32 value) {
    s32 frame;

    frame = game_frame_count;
    if (frame + 3 < D_00221928) {
        D_00221928 = frame;
    }
    if (D_00221928 < frame) {
        D_00221928 = frame;
        func_L01_0063B1E8(D_357D68, value);
    }
}
