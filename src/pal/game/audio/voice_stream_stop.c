/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"

typedef struct AudioEntry {
    s32 handle;
    u16 id;
    u8 kind;
    u8 flags;
    u8 state;
    u8 previous;
    u8 pad0A[0xE];
    u32 userdata;
    s32 unknown1C;
    f32 gain;
    f32 envelope;
    f32 remaining;
    f32 rate;
    u8 pad30[0x20];
} AudioEntry;

extern void *func_0048A970(u32 arg0);

/* Starts a fade-out of the entry named by id over duration: sets the remaining time, the stop flag and the rate. */
s32 voice_stream_stop(void *manager, u32 id, f32 duration)
{
    AudioEntry *entry;
    s32 result = 0;

    entry = func_0048A970(id);
    if (entry != 0) {
        result = 1;
        entry->remaining = duration;
        entry->flags |= 8;
        entry->rate = 1.0f / duration;
    }
    return result;
}
