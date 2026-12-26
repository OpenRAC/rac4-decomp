#include "common.h"
#include "names/levels.h"

extern u8 D_0021E598;

/* Returns the byte at D_0021E598. */
u8 font_get_scale_rounding_level(void) {
    return D_0021E598;
}
