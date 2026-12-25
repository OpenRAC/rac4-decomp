/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/levels.h"
void *func_L00_004F86B0();                          /* extern */

/* Empties the current error queue. */
void err_clear_error(void) {
    void *state;

    state = func_L00_004F86B0();
    (*(s32 *)((u8 *)(state) + 0x188)) = 0;
    (*(s32 *)((u8 *)(state) + 0x18C)) = 0;
}
