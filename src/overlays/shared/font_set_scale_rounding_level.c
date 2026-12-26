#include "common.h"
#include "names/levels.h"

extern s8 D_0021E598;

/* Stores a byte at D_0021E598. */
void font_set_scale_rounding_level(s8 value) {
    D_0021E598 = value;
}
