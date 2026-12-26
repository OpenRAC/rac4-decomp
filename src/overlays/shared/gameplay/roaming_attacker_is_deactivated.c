#include "common.h"
#include "names/levels.h"

// Return 1 when the linked object's +0x460 byte is 0 and the object's +0x20 byte is 0xD.
s64 roaming_attacker_is_deactivated(u8 *object) {
    s64 result = 0;
    if (*(u8 *)(*(u8 **)(object + 0xAC) + 0x460) == 0) {
        s32 t = *(u8 *)(object + 0x20) == 0xD;
        result = t;
    }
    return result;
}
