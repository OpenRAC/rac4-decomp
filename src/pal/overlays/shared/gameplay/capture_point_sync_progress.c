/* cflags: -Wa,-mips4 */
#include "common.h"
#include "names/pal/levels.h"

/* Evaluate the existing whole-file interlocked-transfer assembler profile. */
extern f32 capture_point_get_team_sign(s32 selector);
extern void capture_point_send_progress(void *target, f32 value);
extern void capture_point_send_captured(void *target, s32 value_a, s32 value_b);

/* Sends an update when the capture point's progress has reached a team's target value, or when
   its quarter-step changes, and remembers the last value sent. Returns 0. */
s32 capture_point_sync_progress(void *moby) {
    void *pvars;
    s32 to_team;
    s32 from_team;
    f32 last_step;
    f32 progress;

    pvars = *(void **)((u8 *)moby + 0xAC);
    to_team = *(s32 *)((u8 *)pvars + 8);
    if (to_team != 10 &&
        *(f32 *)pvars == capture_point_get_team_sign(to_team) &&
        ((from_team = *(s32 *)((u8 *)pvars + 4), from_team == 10) ||
         *(f32 *)pvars == -capture_point_get_team_sign(from_team))) {
        capture_point_send_captured(moby, *(s32 *)((u8 *)pvars + 8),
                         *(s32 *)((u8 *)pvars + 0x10));
        goto cache_current;
    }
    last_step = *(f32 *)((u8 *)pvars + 0x1C) * 4.0f;
    progress = *(f32 *)pvars;
    if ((s32)last_step != (s32)(progress * 4.0f)) {
        capture_point_send_progress(moby, progress);
cache_current:
        *(f32 *)((u8 *)pvars + 0x1C) = *(f32 *)pvars;
    }
    return 0;
}
