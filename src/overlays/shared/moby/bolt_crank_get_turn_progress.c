#include "common.h"
#include "names/levels.h"

// Return the float at +0x74 of the linked +0xAC object.
f32 bolt_crank_get_turn_progress(u8 *object) {
    return *(f32 *)(*(u8 **)(object + 0xAC) + 0x74);
}
