#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern void platform_set_mode(void *, s32, f32);

/* In mode 4, leaves it once the timed cycle's window is over, going to mode 5 or 0. Returns 1 if
   it did. */
s32 platform_end_timed_mode(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 period;
    s32 window_start;
    s32 window_end;
    s32 phase;
    if (*(s16 *)(vars + 0xF0) != 4) return 0;
    period = *(s16 *)(vars + 0x138);
    if (period == -1) return 0;
    window_start = (s32)(period * *(f32 *)(vars + 0x130));
    window_end = (s32)(period * *(f32 *)(vars + 0x134));
    phase = game_frame_count % period;
    if (phase < window_start || phase >= window_end) {
        platform_set_mode(moby, *(s16 *)(vars + 0x13A) == -1 ? 0 : 5, 0.0f);
        return 1;
    }
    return 0;
}
