/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void kernel_write_word(u32, s32);

/* Writes the value to the timer 2 compare register (0x10001020). */
void set_timer2_compare(s32 value) {
    kernel_write_word(0xB0001020, value);
}
