#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern void platform_set_mode(void *, s32, f32);

/* With a timed cycle, switches to mode 4 and returns 1 inside the cycle's window; in the 90
   frames before it, blinks the platform red. Returns 0 otherwise. */
s32 platform_start_timed_mode(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 period;
    s32 window_start;
    s32 window_end;
    s32 phase;
    period = *(s16 *)(vars + 0x138);
    if (period == -1) return 0;
    window_start = (s32)(period * *(f32 *)(vars + 0x130));
    window_end = (s32)(period * *(f32 *)(vars + 0x134));
    phase = game_frame_count % period;
    if (phase >= window_start && phase < window_end) {
        platform_set_mode(moby, 4, 0.0f);
        return 1;
    }
    if ((phase < window_start && window_start - 90 < phase) || (window_end < phase && *(s16 *)(vars + 0x138) + window_start - 90 < phase)) {
        if (game_frame_count % 30 < 15) {
            *(s32 *)((u8 *)moby + 0x60) = 0xFF0000FF;
        }
    }
    return 0;
}
