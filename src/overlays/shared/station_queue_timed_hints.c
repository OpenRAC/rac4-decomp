#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* Looks up the entry for the current slot and, when its flag byte is set, sends five markers. */
extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 func_L00_00702698();
extern u16 station_timed_hint_record[];
extern u8 level_progress_short[];

void station_queue_timed_hints(void)
{
    s32 n;
    s32 r;
    s32 k;
    u8 *e;
    f32 zero;
    f32 one;
    f32 big;

    if (station_timed_hint_record[0] == 0) {
        r = func_L00_00702698(0x72, &n);
        k = r * 0xC + ((n - 1) % 20) * 0x304;
        e = (u8 *)level_progress_short + k;
        if (e[9] != 0) {
            zero = 0.0f;
            one = 1.0f;
            big = 64.0f;
            func_L00_005C9638(0x2AC0, 0x414, 3, 0, zero, one, zero, big);
            func_L00_005C9638(0x2AC1, 0x415, 3, 0, zero, one, zero, big);
            func_L00_005C9638(0x2AC2, 0x416, 3, 0, zero, one, zero, big);
            func_L00_005C9638(0x2AC3, 0x417, 3, 0, zero, one, zero, big);
            func_L00_005C9638(0x2AC4, 0x418, 3, 0, zero, one, zero, big);
        }
    }
}
