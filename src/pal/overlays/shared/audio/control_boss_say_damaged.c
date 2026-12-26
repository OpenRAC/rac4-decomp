/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
extern s32 game_frame_count;
extern s16 message_queue_count[];
extern s32 rand_pick_no_repeat(void *, s32, ...);
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
/* Select an event from the supplied damage and ratio, then publish its timestamps. */
void control_boss_say_damaged(void *arg0, f32 amount) {
    u8 *p = *(u8 **)((u8 *)arg0 + 0xAC);
    if ((s32)((u32)game_frame_count - 4500U) < *(s32 *)(p + 0x240)) return;
    if ((s32)((u32)game_frame_count - 750U) < *(s32 *)(p + 0x21C)) return;
    if (message_queue_count[0]) return;
    if (amount > 50.0f) {
        *(s32 *)(p+0x218) = rand_pick_no_repeat(p+0x244, 3, 0x2B10, 0x2B11, 0x2B12);
    } else if (*(f32 *)(p+0x50)/(f32)*(s32 *)(p+0x54) < 0.1f) {
        *(s32 *)(p+0x218) = rand_pick_no_repeat(p+0x244, 2, 0x2B13, 0x2B14);
    } else {
        *(s32 *)(p+0x218) = rand_pick_no_repeat(p+0x244, 7, 0x2B1C, 0x2B1D, 0x2B1E, 0x2B1F, 0x2B20, 0x2B21, 0x2B1B);
    }
    if (*(s32 *)(p+0x218) >= 0) {
        *(s32 *)(p+0x240) = game_frame_count;
        *(s32 *)(p+0x21C) = game_frame_count;
        message_request_pal(*(s16 *)(p+0x218),-1,2,0,0.75f,1.0f,0.0f,64.0f);
    }
}
