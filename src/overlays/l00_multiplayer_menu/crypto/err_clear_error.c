/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/levels.h"
void *ERR_get_state();                          /* extern */

/* Empties the current error queue. */
void err_clear_error(void) {
    void *state;

    state = ERR_get_state();
    (*(s32 *)((u8 *)(state) + 0x188)) = 0;
    (*(s32 *)((u8 *)(state) + 0x18C)) = 0;
}
