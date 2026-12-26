/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

s32 mpeg_skip_bits();

/* Forwards its arguments unchanged to the bit skipping routine. */
void mpeg_macroblock_skip_bits(void) {
    mpeg_skip_bits();
}
