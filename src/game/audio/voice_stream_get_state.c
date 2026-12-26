#include "common.h"
#include "names/game.h"

extern void *voice_stream_from_handle(s32 id);

// Look up the record for id; when found, store its byte at offset 8 into *out and return 1, else return 0.
s32 voice_stream_get_state(s32 unused0, s32 id, s32 *out) {
    s32 result = 0;
    u8 *object = (u8 *)voice_stream_from_handle(id);
    if (object != 0) {
        result = 1;
        if (out != 0) {
            *out = object[8];
        }
    }
    return result;
}
