/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void mpeg_header_skip_bits(void *, s32);

/* from rac3-decomp's func_00134D60 */
void mpeg_skip_start_code(void *s) {
    mpeg_header_skip_bits(s, 0x20);
}
