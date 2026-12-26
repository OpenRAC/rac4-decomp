#include "common.h"
#include "names/game.h"

extern void *voice_stream_from_handle(u32 arg0);

// Looks up the record for id; when found, stores fparg0 at +0x30 and fparg1 at +0x34 and returns 1, else 0.
s32 sound_stream_set_distance_range(s32 unused0, s32 id, f32 fparg0, f32 fparg1) {
    s32 result = 0;
    u8 *obj;

    obj = voice_stream_from_handle(id);
    if (obj != NULL) {
        *(f32 *)(obj + 0x30) = fparg0;
        result = 1;
        *(f32 *)(obj + 0x34) = fparg1;
    }
    return result;
}
