#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
    u8 pad110[0x90];
    s32 f1A0;
} Type1;

extern Type1 *first_player_pad;
extern s32 game_frame_count;
extern s32 play_time_frames;
s32 D_00220094 = 0;

/* Counts the frames in a row where the object at `first_player_pad` is idle (flag +0x1A0 clear and the four floats at
 * +0x100..+0x10C zero), then steps the frame counters `game_frame_count` and `play_time_frames`. */
void play_time_tick_with_pad_idle(void)
{
    Type1 *p = first_player_pad;

    if (p->f1A0 != 0 || p->f108 != 0.0f || p->f10C != 0.0f || p->f100 != 0.0f || p->f104 != 0.0f) {
        D_00220094 = 0;
    } else {
        D_00220094++;
    }
    game_frame_count++;
    play_time_frames++;
}
