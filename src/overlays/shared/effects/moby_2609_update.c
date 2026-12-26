/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 timer_tick_halfword(u16 *);
extern f32 lerp_float(f32, f32, f32);
extern void moby_set_width_height(void *, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_delete(void *);

/* Updates a flat effect in two steps: it grows in height over 6 frames at width 4, then over 40
   frames widens to 10, shrinks in height to 1, fades out and is removed. */
void moby_2609_update(u8 *moby) {
    switch (moby[0x20]) {
    case 0:
        {
            u8 flags = moby[0xBE];
            s32 first_frame;
            if ((flags ^ 1) & 1) {
                first_frame = 1;
                moby[0xBE] = flags | 1;
            } else {
                first_frame = 0;
            }
            if (first_frame) {
                *(u16 *)(moby + 0x6A) = 6;
            }
        }
        timer_tick_halfword((u16 *)(moby + 0x6A));
        moby_set_width_height(moby, 4.0f, lerp_float(10.0f, 0.0f, (f32)*(u16 *)(moby + 0x6A) / 6.0f));
        if (*(u16 *)(moby + 0x6A) == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        {
            u8 flags = moby[0xBE];
            s32 first_frame;
            if ((flags ^ 1) & 1) {
                first_frame = 1;
                moby[0xBE] = flags | 1;
            } else {
                first_frame = 0;
            }
            if (first_frame) {
                *(u16 *)(moby + 0x6A) = 0x28;
            }
        }
        timer_tick_halfword((u16 *)(moby + 0x6A));
        {
            f32 time_left = (f32)*(u16 *)(moby + 0x6A)
/ 40.0f;
            f32 width = lerp_float(10.0f, 4.0f, time_left);
            moby_set_width_height(moby, width, lerp_float(1.0f, 10.0f, time_left));
            moby[0x23] = (u8)(s32)(time_left * 128.0f);
            if (*(u16 *)(moby + 0x6A) == 0) {
                moby_delete(moby);
            }
        }
        break;
    }
}
