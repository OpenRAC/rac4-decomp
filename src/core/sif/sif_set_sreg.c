/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sif_sregs_short[];

/* Sets a SIF software register and returns the value. */
s32 sif_set_sreg(s32 index, s32 value) {
    sif_sregs_short[index] = value;
    return value;
}
