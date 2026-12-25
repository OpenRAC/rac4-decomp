/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 tty_initialized;

/* Clears the flag that says the TTY has been opened. */
void tty_reset_initialized(void) {
    tty_initialized = 0;
}
