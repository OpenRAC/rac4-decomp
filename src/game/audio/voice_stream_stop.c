/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

extern void *voice_stream_from_handle(u32 arg0);

/* Looks up the record for id; if there is one, store value at +0x28, set bit 3 of the flags byte, store 1/value at +0x2C and return 1. */
s32 voice_stream_stop(s32 unused, u32 id, f32 value) {
    u8 *obj;
    s32 result = 0;

    obj = voice_stream_from_handle(id);
    if (obj != NULL) {
        result = 1;
        *(f32 *)(obj + 0x28) = value;
        obj[7] |= 8;
        *(f32 *)(obj + 0x2C) = 1.0f / value;
    }
    return result;
}
