/* cflags: -G0 */
#include "common.h"

/* Sets the flag at 0x20. */
void func_01EEEDC4(u8 *object) {
    *(s32*)(object + 0x20) = 1;
}
