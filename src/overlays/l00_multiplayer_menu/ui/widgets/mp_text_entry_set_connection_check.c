#include "common.h"
#include "names/levels.h"

/* Sets the text entry screen's flag at +0x360, which makes the update give up when the
   connection state is not 2. */
void mp_text_entry_set_connection_check(void *screen, s32 enabled) {
    ((u8 *)screen)[0x360] = (u8)enabled;
}
