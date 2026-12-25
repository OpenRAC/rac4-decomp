/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

s32 kprintf(void *, s32);
extern s32 D_00195770[];

/* Prints message `message` through kprintf using the format at D_00195770. */
void func_001464C0(s32 message) {
    kprintf(D_00195770, message);
}
