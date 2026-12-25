/* cflags: -Wa,-mips4 */
#include "common.h"

/* Evaluate the existing whole-file interlocked-transfer assembler profile. */
extern f32 func_L41_00441CE0(s32 selector);
extern void func_L41_00441D48(void *target, f32 value);
extern void func_L41_00441E20(void *target, s32 value_a, s32 value_b);

/* Sends an update when the capture point's progress has reached a team's target value, or when
   its quarter-step changes, and remembers the last value sent. Returns 0. */
s32 func_L41_00442010(void *moby) {
    void *pvars;
    s32 to_team;
    s32 from_team;
    f32 last_step;
    f32 progress;

    pvars = *(void **)((u8 *)moby + 0xAC);
    to_team = *(s32 *)((u8 *)pvars + 8);
    if (to_team != 10 &&
        *(f32 *)pvars == func_L41_00441CE0(to_team) &&
        ((from_team = *(s32 *)((u8 *)pvars + 4), from_team == 10) ||
         *(f32 *)pvars == -func_L41_00441CE0(from_team))) {
        func_L41_00441E20(moby, *(s32 *)((u8 *)pvars + 8),
                         *(s32 *)((u8 *)pvars + 0x10));
        goto cache_current;
    }
    last_step = *(f32 *)((u8 *)pvars + 0x1C) * 4.0f;
    progress = *(f32 *)pvars;
    if ((s32)last_step != (s32)(progress * 4.0f)) {
        func_L41_00441D48(moby, progress);
cache_current:
        *(f32 *)((u8 *)pvars + 0x1C) = *(f32 *)pvars;
    }
    return 0;
}
