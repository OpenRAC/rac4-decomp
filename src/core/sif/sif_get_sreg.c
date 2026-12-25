/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sif_sregs_short[];

/* Returns the value of a SIF software register. */
s32 sif_get_sreg(s32 index) {
    return sif_sregs_short[index];
}
