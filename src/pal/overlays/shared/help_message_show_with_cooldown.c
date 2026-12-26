#include "common.h"
#include "pal/record_001F1480.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

u32 play_time_frames = 0;
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);

/* Starts the indexed effect unless it was started within the given number of ticks, recording
   the start time; returns 0 when it is skipped. */
s32 help_message_show_with_cooldown(s16 arg0, s16 index, u32 cooldown, s32 arg3)
{
    if (message_records[index].f4 == 0 || cooldown < play_time_frames - message_records[index].f4) {
        if (message_records[index].f4 < play_time_frames)
            message_records[index].f4 = play_time_frames;
        return message_request_pal(arg0, index, arg3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    return 0;
}
