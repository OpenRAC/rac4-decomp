#include "common.h"
#include "pal/record_001F1480.h"
#include "names/pal/resident_data.h"

u32 D_0021DAF0 = 0;
extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);

/* Starts the indexed effect unless it was started within the given number of ticks, recording
   the start time; returns 0 when it is skipped. */
s32 func_L00_005CABB0(s16 arg0, s16 index, u32 cooldown, s32 arg3)
{
    if (message_records[index].f4 == 0 || cooldown < D_0021DAF0 - message_records[index].f4) {
        if (message_records[index].f4 < D_0021DAF0)
            message_records[index].f4 = D_0021DAF0;
        return func_0045DFC8(arg0, index, arg3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    return 0;
}
