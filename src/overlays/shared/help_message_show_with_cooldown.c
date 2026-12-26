#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u32 last_shown_time;
    s32 f4;
    s32 f8;
} HelpMessageRecord;

typedef struct {
    s32 f0;
    HelpMessageRecord e[256];
} HelpMessageRecords;

extern HelpMessageRecords message_records_short;
extern u32 play_time_frames;
extern s32 func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);

/* Starts the indexed effect unless it was started within the given number of ticks, recording
   the start time; returns 0 when it is skipped. */
s32 help_message_show_with_cooldown(s16 arg0, s16 index, u32 cooldown, s32 arg3) {
    u32 last_time = message_records_short.e[index].last_shown_time;
    u32 now = play_time_frames;

    if (last_time == 0 || cooldown < now - last_time) {
        if (last_time < now) {
            message_records_short.e[index].last_shown_time = now;
        }
        return func_L00_005C9638(arg0, index, (s16)arg3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    } else {
        return 0;
    }
}
