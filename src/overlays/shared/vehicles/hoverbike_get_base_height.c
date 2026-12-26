#include "common.h"
#include "names/levels.h"

/* Returns the float at offset 0x18 of the block passed in. */
f32 hoverbike_get_base_height(volatile f32 *values) {
    return values[6];
}
