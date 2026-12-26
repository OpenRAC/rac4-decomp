#include "common.h"
#include "names/pal/levels.h"

extern s64 hover_drone_is_destroyed(int objectbits);
extern s32 hover_drone_is_gone(void *object);

f32 hover_drone_get_remaining_fraction(void *object)
{
    void *payload = *(void **)((u8 *)object + 0xAC);
    s32 count;
    f32 numerator;
    f32 denominator;

    if (hover_drone_is_destroyed((s32)object) != 0)
        goto one;
    if (hover_drone_is_gone(object) != 0)
        return 0.0f;
    count = *(s32 *)((u8 *)payload + 0x284);
    if (count == 0) {
one:
        return 1.0f;
    } else {
        numerator = *(f32 *)((u8 *)payload + 0x280);
        denominator = (f32)count;
        return 1.0f - numerator / denominator;
    }
}
