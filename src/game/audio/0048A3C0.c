#include "common.h"
typedef struct {
    char pad[0x38];
    s32 x;
    s32 y;
} Object;
extern Object *func_0048A970(u32);
/* Stores two values, scaled by 1024, in the sound stream found by the handle. Returns 1, or 0
   when the handle is stale. */
s32 func_0048A3C0(f32 x, f32 y, void *unused, u32 handle)
{
    s32 result = 0;
    Object *stream = func_0048A970(handle);
    if (stream) {
        stream->x = (s32)(x * 1024.0f);
        stream->y = (s32)(y * 1024.0f);
        result = 1;
    }
    return result;
}
