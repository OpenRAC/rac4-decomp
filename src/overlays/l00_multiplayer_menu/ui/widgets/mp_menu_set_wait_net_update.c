/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_menu_wait_net_update_enabled;
/* Read the old byte and replace it with the caller byte, returning the previous byte. */

/* Sets the byte at `mp_menu_wait_net_update_enabled` and returns its previous value. */
u8 mp_menu_set_wait_net_update(u8 value) {
    u8 previous;

    previous = mp_menu_wait_net_update_enabled;
    mp_menu_wait_net_update_enabled = value;
    return previous;
}
