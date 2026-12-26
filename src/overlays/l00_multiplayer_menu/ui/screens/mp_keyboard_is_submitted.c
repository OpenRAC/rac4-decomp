#include "common.h"
#include "names/levels.h"

// Return the halfword at +0x274.
s16 mp_keyboard_is_submitted(u8 *object) {
    return *(s16 *)(object + 0x274);
}
