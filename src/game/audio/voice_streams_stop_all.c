#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char pad[7];
    u8 flags, state;
    char rest[0x47];
} Entry;
typedef void (*Callback)(void *, f32);
extern Entry voice_streams[];
extern void *libc_memset(void *, s32, u32);
extern void sound_stream_wait_all_stopped(void *, Entry **, s32, Callback, void *);
/* Marks every active voice stream to stop; when `wait` is set, updates the streams until they
   have ended or `timeout` frames passed, calling `callback` each frame. Returns 1. */
s32 voice_streams_stop_all(void *manager, s32 wait, s32 timeout, Callback callback, void *user)
{
    Entry *stopping[3];
    Entry *slot;
    Entry **out;
    s32 i;
    libc_memset(stopping, 0, 12);
    slot = voice_streams;
    out = stopping;
    for (i = 0; i < 3; i++, slot++) {
        if (slot->state) {
            stopping[i] = slot;
            slot->flags |= 8;
        }
    }
    if (wait)
        sound_stream_wait_all_stopped(manager, stopping, timeout, callback, user);
    return 1;
}
