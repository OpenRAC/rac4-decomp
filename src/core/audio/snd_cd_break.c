#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Calls `snd_queue_command` with 0x37 when the flag at `snd_streaming_ready` is set, otherwise returns `cd_break`'s result. */
extern s32 cd_break();
extern void snd_queue_command(s32, s32, void *, s32, s32);
s32 snd_streaming_ready = 0;

/* Stops the current disc read: directly with the CD library when streaming is off, otherwise by
   queuing sound command 0x37. */
s32 snd_cd_break(void) {
    if (snd_streaming_ready == 0) {
        return cd_break();
    }
    snd_queue_command(0x37, 0, 0, 0, 0);
    return 1;
}
