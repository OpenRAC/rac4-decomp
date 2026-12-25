/* PAL version of func_L01_004907C8: frame counts for 50 Hz. */
#include "common.h"

void *D_gp_obj = 0;
extern void func_L00_00714A30(u8 *);
extern void func_L01_00591BD8(u8 *, s32, s32);

/* In state 0, sets up the objective: marks the goal counter shown when there is a goal, turns
   the time limit in seconds into 60ths, records it as the current objective and enters state 1.
   Returns 1 then. */
s32 func_L01_00491F08__pal(u8 *moby) {
    u8 *pvars;
    s32 seconds;

    if (moby[0x20] != 0) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0xAC);
    moby[0x30] = 0xFF;
    if (*(s32 *)(pvars + 0x6C) >= 0) {
        *(s32 *)(pvars + 0x80) = 1;
    }
    seconds = *(s32 *)(pvars + 0x70);
    *(s32 *)(pvars + 0x84) = (seconds < 0) ? 0 : (s32)((f32)seconds * 50.0f);
    func_L00_00714A30(moby);
    D_gp_obj = moby;
    func_L01_00591BD8(moby, 1, -1);
    return 1;
}
