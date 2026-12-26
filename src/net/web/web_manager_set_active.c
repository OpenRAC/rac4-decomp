/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

/* Sets the word at 0x1C, the manager's active flag. */
void web_manager_set_active(u8 *manager) {
    *(s32*)(manager + 0x1C) = 1;
}
