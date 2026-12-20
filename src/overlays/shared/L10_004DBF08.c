#include "common.h"
/* Donor: src/overlays/shared/L02_004CF710.c at 5c5ffde3. */

extern s32 func_L01_004DDA98(void);

/* Converts the local predicate to zero or one as a float. */
f32 func_L10_004DBF08(void) {
    if (func_L01_004DDA98()) return 1.0f;
    return 0.0f;
}
