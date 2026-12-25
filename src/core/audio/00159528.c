#include "common.h"
#include "names/resident_data.h"

/* Calls func_00158C60 with 0x37 when the flag at `snd_streaming_ready` is set, otherwise returns func_00138048's result. */
extern s32 func_00138048();
extern void func_00158C60(s32, s32, void *, s32, s32);
s32 snd_streaming_ready = 0;

/* Stops the current disc read: directly with the CD library when streaming is off, otherwise by
   queuing sound command 0x37. */
s32 func_00159528(void) {
    if (snd_streaming_ready == 0) {
        return func_00138048();
    }
    func_00158C60(0x37, 0, 0, 0, 0);
    return 1;
}
