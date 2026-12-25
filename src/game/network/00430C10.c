#include "common.h"
#include "names/game.h"
typedef struct __attribute__((packed,aligned(4))) Type1 { u64 f0; s32 f8; } Type1;
extern s32 guber_type7_spawn_event(s32, s32, s32 *, s32);
extern void guber_event_write(s32, void *, s32);
static inline void put(s32 handle, s32 v) { guber_event_write(handle, &v, 4); }
/* Starts a network message (type 0x1AFC, 0x40 bytes) to the given target and writes two 12-byte
   blocks and two words into it. Returns the result of starting the message. */
s32 func_00430C10(s32 target, Type1 *first_block, Type1 *second_block, s32 arg3, s32 arg4) {
    Type1 first;
    Type1 second;
    s32 handle;
    s32 result;
    first = *first_block;
    second = *second_block;
    handle = 0;
    result = guber_type7_spawn_event(0x1AFC, 0x40, &handle, target);
    if (handle != 0) {
        guber_event_write(handle, &first, 12);
        guber_event_write(handle, &second, 12);
        put(handle, arg3);
        put(handle, arg4);
    }
    return result;
}
