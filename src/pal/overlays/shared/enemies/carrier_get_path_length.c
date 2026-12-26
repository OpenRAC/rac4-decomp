/* cflags: @ee29 -O2 -G0 -fno-schedule-insns */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x20];
    u8 mode;
} ObjectState;

typedef struct {
    u8 pad00[0x168];
    u8 enabled;
    u8 pad169[0x47];
    s32 index;
    f32 offset;
    u8 pad1B8[0xDAC - 0x1B8];
    f32 value;
} Settings;

extern f32 path_get_length_by_id(s32 index, f32 value, f32 offset, s32 mode, f32 current);

/* Mode 4 can keep the current value without consulting the index. */
f32 carrier_get_path_length(ObjectState *obj, Settings *settings, f32 current)
{
    f32 offset;
    f32 value;

    if (obj->mode != 4) {
        offset = settings->offset;
        value = settings->value;
    } else if (settings->enabled) {
        return current;
    } else {
        offset = settings->offset;
        value = settings->value;
    }
    return path_get_length_by_id(settings->index, value, offset, 1, current);
}
