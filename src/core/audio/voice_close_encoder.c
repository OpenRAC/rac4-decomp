/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void (*voice_free_memory_view[])(s32);

extern u16 voice_instance_count_view[];

s32 voice_free_analysis(u8 *);

// Destroys the object, releasing its sub-objects and clearing the owner's pointer.
s32 voice_close_encoder(u8 **arg0) {
    u8 *obj;

    if (arg0 == 0) {
        return 0x181A;
    }
    if (*arg0 == 0 || *(s64 *)*arg0 != 0xFACE) {
        return 0x17D4;
    }
    if ((*arg0)[0x18] != 0xA) {
        return 0x17E3;
    }
    voice_instance_count_view[0] = voice_instance_count_view[0] - 1;
    obj = *arg0;
    *(s64 *)obj = 0;
    voice_free_analysis(obj + 0x1C);
    if (*(s32 *)(obj + 0x30) != 0) {
        voice_free_memory_view[0](*(s32 *)(obj + 0x30));
        *(s32 *)(obj + 0x30) = 0;
    }
    if (*(s32 *)(obj + 0x34) != 0) {
        voice_free_memory_view[0](*(s32 *)(obj + 0x34));
        *(s32 *)(obj + 0x34) = 0;
    }
    if (obj != 0) {
        voice_free_memory_view[0]((s32)obj);
    }
    *arg0 = 0;
    return 0;
}
