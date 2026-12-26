/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void (*voice_free_memory_view[])(s32);

s32 voice_free_speech_detector(s32 *);
s32 voice_free_histogram(s32 *);

// Validates the object and releases its children.
s32 voice_free_activity_detector(u8 *arg0) {
    u8 *holder;
    u8 *obj;

    if (arg0 == 0 || *(s64 *)arg0 != 0xFACE) {
        return 0x17D4;
    }
    if (arg0[0x18] != 0xA) {
        return 0x17DE;
    }
    holder = *(u8 **)(arg0 + 0x1C);
    obj = *(u8 **)(holder + 0x4C);
    if (voice_free_speech_detector((s32 *)(obj + 4)) != 0) {
        return 0x17E8;
    }
    if (voice_free_histogram((s32 *)(obj + 8)) != 0) {
        return 0x17E8;
    }
    if (obj != 0) {
        voice_free_memory_view[0]((s32)obj);
    }
    return 0;
}
