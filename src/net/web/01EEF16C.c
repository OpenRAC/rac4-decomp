/* cflags: -G0 */
#include "common.h"

/* Sets the word at 0x1C, the manager's active flag. */
void func_01EEF16C(u8 *manager) {
    *(s32*)(manager + 0x1C) = 1;
}
