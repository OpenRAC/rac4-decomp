#include "common.h"
#include "names/levels.h"

// Return 1 when the object's +0x69 byte is 7 and its +0x20 byte is 0xF.
s64 drone_is_destroyed(u8 *object) {
    s64 result = 0;
    if (*(u8 *)(object + 0x69) == 7) {
        s32 t = *(u8 *)(object + 0x20) == 0xF;
        result = t;
    }
    return result;
}
