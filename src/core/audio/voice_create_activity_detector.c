/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_create_histogram(s32 **arg0);
extern s32 voice_create_speech_detector(void *arg0, s32 arg1, f32 arg2);
extern s32 *(*voice_alloc_view[])(s32, s32);

/* Allocates and initialises the child object of the validated parent. */
s32 voice_create_activity_detector(u8 *arg0) {
    u8 *holder;
    u8 *obj;

    if (arg0 == 0 || *(s64 *)arg0 != 0xFACE) {
        return 0x17D4;
    }
    holder = *(u8 **)(arg0 + 0x1C);
    obj = (u8 *)voice_alloc_view[0](1, 0x20);
    *(u8 **)(holder + 0x4C) = obj;
    if (obj == 0) {
        return 0x1770;
    }
    if (voice_create_speech_detector(obj + 4, 0xA0, 8000.0f) != 0) {
        return 0x1770;
    }
    if (voice_create_histogram((s32 **)(obj + 8)) != 0) {
        return 0x1770;
    }
    *(u8 **)obj = arg0;
    *(u16 *)(obj + 0x14) = 0;
    *(u8 *)(obj + 0x1E) = 0;
    return 0;
}
