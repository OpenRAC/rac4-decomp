/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 D_0016F810;

/* Clears D_0016F810, probably the record of which VU program is loaded. */
void voice_reset_program_cache(void) {
    D_0016F810 = 0;
}
