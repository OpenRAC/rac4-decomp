/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void kernel_write_word(u32, s32);

/* from rac3-decomp's func_00125110 */
void set_timer2_mode(s32 a) {
    kernel_write_word(0xB0001010, a);
}
